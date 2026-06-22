#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <time.h>

#include <uci.h>
#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include "types.h"
#include "error_codes.h"
#include "sysutils.h"
#include "logger.h"
#include "ubusutils.h"

int get_network_info(NetworkInfo *list, int max_interfaces, struct ubus_context *ubus)
{

    struct uci_context *uci;
    struct uci_package *pkg;
    struct uci_element *e;

    uint32_t id;

    int count = 0;

    uci = uci_alloc_context();
    if (!uci)
        return -1;

    if (uci_load(uci, "network", &pkg) != UCI_OK) {
        uci_free_context(uci);
        return -1;
    }

    uci_foreach_element(&pkg->sections, e) {
        struct uci_section *s = uci_to_section(e);

        if (strcmp(s->type, "interface") != 0)
            continue;

        if (strcmp(s->e.name, "loopback") == 0)
            continue;

        if (count >= max_interfaces)
            break;

        NetworkInfo *info = &list[count];
        memset(info, 0, sizeof(NetworkInfo));

        char path[128];
        snprintf(path, sizeof(path), "network.interface.%s", s->e.name);

        if (ubus_lookup_id(ubus, path, &id) != 0)
            continue;

        IfaceCbData cb = {
            .info = info,
            .ctx = ubus
        };

        ubus_invoke(ubus, id, "status", NULL, ubus_iface_cb, &cb, 3000);

        /* Skip if no device or no IP */
        if (strlen(info->name) == 0 || strlen(info->ip) == 0)
            continue;

        /* ---- second ubus call: device stats ---- */
        char dev_path[] = "network.device";

        if (ubus_lookup_id(ubus, dev_path, &id) == 0) {
            struct blob_buf b = {0};
            blob_buf_init(&b, 0);

            blobmsg_add_string(&b, "name", info->name);

            ubus_invoke(ubus, id, "status", b.head, ubus_dev_cb, info, 3000);

            blob_buf_free(&b);
        }

        count++;
    }

    uci_unload(uci, pkg);
    uci_free_context(uci);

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

    
    *net_count = get_network_info(nets, MAX_INTERFACES, ctx);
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

void mask_to_string(int mask, char *out)
{
    uint32_t m = (mask == 0) ? 0 : (~0U << (32 - mask));

    snprintf(out, INET_ADDRSTRLEN, "%u.%u.%u.%u",
             (m >> 24) & 0xFF,
             (m >> 16) & 0xFF,
             (m >> 8) & 0xFF,
             m & 0xFF);
}
