#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <time.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include "types.h"
#include "error_codes.h"
#include "sysutils.h"
#include "logger.h"
#include "ubusutils.h"

int get_net_stats(const char *iface, unsigned long long *rx, unsigned long long *tx)
{
    FILE *fp = fopen("/proc/net/dev", "r");
    if (!fp)
        return NETFILE_ERR;

    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        char name[IFNAMSIZ];
        unsigned long long rbytes, tbytes;

        sscanf(line, " %[^:]: %llu %*u %*u %*u %*u %*u %*u %*u %llu",
               name, &rbytes, &tbytes);

        if (strcmp(name, iface) == 0) {
            *rx = rbytes;
            *tx = tbytes;
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return NETNOTFOUND_ERR;
}

int get_network_info(NetworkInfo *list, int max)
{
    struct ifaddrs *ifaddr, *ifa;
    int count = 0;

    if (getifaddrs(&ifaddr) == -1)
        return IFADDR_ERR;

    for (ifa = ifaddr; ifa != NULL && count < max; ifa = ifa->ifa_next) {
        if (!ifa->ifa_addr) continue;

        if (ifa->ifa_addr->sa_family == AF_INET &&
            !(ifa->ifa_flags & IFF_LOOPBACK)) {

            NetworkInfo net;
            memset(&net, 0, sizeof(net));

            strcpy(net.name, ifa->ifa_name);

            struct sockaddr_in *addr = (struct sockaddr_in *)ifa->ifa_addr;
            struct sockaddr_in *mask = (struct sockaddr_in *)ifa->ifa_netmask;

            inet_ntop(AF_INET, &addr->sin_addr, net.ip, sizeof(net.ip));
            inet_ntop(AF_INET, &mask->sin_addr, net.netmask, sizeof(net.netmask));

            int ret = get_net_stats(net.name, &net.rx_bytes, &net.tx_bytes);
            if (ret < 0) {
                freeifaddrs(ifaddr);
                return ret;
            }

            list[count++] = net;
        }
    }

    freeifaddrs(ifaddr);
    return count;
}

int handle_info_gather(MemoryInfo *mem, int *uptime, CPUInfo *usage, NetworkInfo *nets, int *net_count, struct ubus_context *ctx)
{
    uint32_t id;

    int retu = ubus_lookup_id(ctx, "system", &id);
    if (retu) {
        log_e("Couldn't find system in ubus");  
        return READMEM_ERR;
    }

    retu = ubus_invoke(ctx, id, "info", NULL, ubus_mem_cb, mem, 3000);
    if (retu) {
        log_e("Couldn't get ram info");
        return READMEM_ERR;
    }

    retu = ubus_invoke(ctx, id, "info", NULL, ubus_uptime_cb, uptime, 3000);
    if (retu) {
        log_e("Couldn't get uptime");
        return READUPT_ERR;
    }

    retu = ubus_invoke(ctx, id, "info", NULL, ubus_cpu_cb, usage, 3000);
    if (retu) {
        log_e("Couldn't get CPU load averages");
        return READUPT_ERR;
    }

    
    *net_count = get_network_info(nets, MAX_INTERFACES);
    switch (*net_count) {
    case NETFILE_ERR:
        log_e("Couldn't open file for network data");
        return NETFILE_ERR;
    case NETNOTFOUND_ERR:
        log_e("Failed to locate network for data");
        return NETNOTFOUND_ERR;
    case IFADDR_ERR:
        log_e("Error running getifaddrs()");
        return IFADDR_ERR;
    }

    return 0;
}

int make_time_str(char *buf, int bufsize)
{
    time_t rawtime;
    struct tm *timeinfo;

    time (&rawtime);
    timeinfo = localtime (&rawtime);
    buf[strftime(buf, bufsize, "%Y-%m-%d %H:%M:%S ", timeinfo)] = '\0';
    if (*buf == '\0')
        return TIMESTR_ERR;

    return 0;
}

int append_file(const char *file, const char *text)
{
    FILE *f = fopen(file, "a");
    if (f == NULL)
        return FILEAPP_ERR;

    fprintf(f, "%s\n", text);
    fclose(f);

    return 0;
}
