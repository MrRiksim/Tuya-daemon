#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include "ubusutils.h"
#include "sysutils.h"
#include "types.h"

enum {
    SYS_MEMORY,
    SYS_UPTIME,
    SYS_LOAD,
    __SYS_MAX,
};

static const struct blobmsg_policy sys_policy[__SYS_MAX] = {
    [SYS_MEMORY] = { .name = "memory", .type = BLOBMSG_TYPE_TABLE },
    [SYS_UPTIME] = { .name = "uptime", .type = BLOBMSG_TYPE_INT32 },
    [SYS_LOAD]   = { .name = "load",   .type = BLOBMSG_TYPE_ARRAY },
};

enum {
    MEM_TOTAL,
    MEM_FREE,
    __MEM_MAX,
};

static const struct blobmsg_policy mem_policy[__MEM_MAX] = {
    [MEM_TOTAL] = { .name = "total", .type = BLOBMSG_TYPE_INT64 },
    [MEM_FREE]  = { .name = "free",  .type = BLOBMSG_TYPE_INT64 },
};

enum {
    IFACE_DEVICE,
    IFACE_IPV4,
    IFACE_UP,
    __IFACE_MAX,
};

static const struct blobmsg_policy iface_policy[__IFACE_MAX] = {
    [IFACE_DEVICE] = { .name = "device",       .type = BLOBMSG_TYPE_STRING },
    [IFACE_IPV4]   = { .name = "ipv4-address", .type = BLOBMSG_TYPE_ARRAY },
    [IFACE_UP]     = { .name = "up",           .type = BLOBMSG_TYPE_BOOL },
};

enum {
    DEV_STATS,
    __DEV_MAX,
};

static const struct blobmsg_policy dev_policy[__DEV_MAX] = {
    [DEV_STATS] = { .name = "statistics", .type = BLOBMSG_TYPE_TABLE },
};

enum {
    STATS_RX,
    STATS_TX,
    __STATS_MAX,
};

static const struct blobmsg_policy stats_policy[__STATS_MAX] = {
    [STATS_RX] = { .name = "rx_bytes", .type = BLOBMSG_TYPE_INT64 },
    [STATS_TX] = { .name = "tx_bytes", .type = BLOBMSG_TYPE_INT64 },
};

enum {
    IPV4_ADDRESS,
    IPV4_MASK,
    __IPV4_MAX,
};

static const struct blobmsg_policy ipv4_policy[__IPV4_MAX] = {
    [IPV4_ADDRESS] = { .name = "address", .type = BLOBMSG_TYPE_STRING },
    [IPV4_MASK]    = { .name = "mask",    .type = BLOBMSG_TYPE_INT32 },
};

void ubus_mem_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    MemoryInfo *info = (MemoryInfo *)req->priv;

    struct blob_attr *tb[__SYS_MAX];
    struct blob_attr *mem_tb[__MEM_MAX];

    /* Parse top-level message */
    blobmsg_parse(sys_policy, __SYS_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[SYS_MEMORY])
        return;

    /* Parse memory object */
    blobmsg_parse(mem_policy, __MEM_MAX, mem_tb, blobmsg_data(tb[SYS_MEMORY]), blobmsg_len(tb[SYS_MEMORY]));

    if (mem_tb[MEM_TOTAL])
        info->total_ram = (unsigned long)blobmsg_get_u64(mem_tb[MEM_TOTAL]) / 1024;

    if (mem_tb[MEM_FREE])
        info->free_ram  = (unsigned long)blobmsg_get_u64(mem_tb[MEM_FREE]) / 1024;
}

void ubus_uptime_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    int *uptime = (int *)req->priv;
    struct blob_attr *tb[__SYS_MAX];

    blobmsg_parse(sys_policy, __SYS_MAX, tb, blob_data(msg), blob_len(msg));

    if (tb[SYS_UPTIME])
        *uptime = blobmsg_get_u32(tb[SYS_UPTIME]);
}

void ubus_cpu_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    CPUInfo *info = (CPUInfo *)req->priv;
    struct blob_attr *tb[__SYS_MAX];
    struct blob_attr *cur;
    int rem;
    int i = 0;

    blobmsg_parse(sys_policy, __SYS_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[SYS_LOAD])
        return;

    /* Iterate through load array */
    blobmsg_for_each_attr(cur, tb[SYS_LOAD], rem) {
        uint32_t raw = blobmsg_get_u32(cur);
        float scaled = raw / 65536.0f;

        if (i == 0)
            info->load_avg_1_min = scaled;
        else if (i == 1)
            info->load_avg_5_min = scaled;
        else if (i == 2)
            info->load_avg_15_min = scaled;

        i++;
    }
}

void ubus_iface_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    IfaceCbData *data = (IfaceCbData *)req->priv;
    struct blob_attr *tb[__IFACE_MAX];

    blobmsg_parse(iface_policy, __IFACE_MAX,
                  tb, blob_data(msg), blob_len(msg));

    /* Skip inactive */
    if (!tb[IFACE_UP] || !blobmsg_get_bool(tb[IFACE_UP]))
        return;

    /* Get device name */
    if (!tb[IFACE_DEVICE])
        return;

    const char *dev = blobmsg_get_string(tb[IFACE_DEVICE]);
    strncpy(data->device, dev, IFNAMSIZ);
    strncpy(data->info->name, dev, IFNAMSIZ);

    /* IPv4 */
    if (tb[IFACE_IPV4]) {
        struct blob_attr *cur;
        int rem;

        blobmsg_for_each_attr(cur, tb[IFACE_IPV4], rem) {
            struct blob_attr *ip_tb[__IPV4_MAX];

            blobmsg_parse(ipv4_policy, __IPV4_MAX,
                          ip_tb,
                          blobmsg_data(cur),
                          blobmsg_len(cur));

            if (ip_tb[IPV4_ADDRESS])
                strncpy(data->info->ip,
                        blobmsg_get_string(ip_tb[IPV4_ADDRESS]),
                        INET_ADDRSTRLEN);

            if (ip_tb[IPV4_MASK])
                mask_to_string(blobmsg_get_u32(ip_tb[IPV4_MASK]),
                               data->info->netmask);

            break;
        }
    }
}

void ubus_dev_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    NetworkInfo *info = (NetworkInfo *)req->priv;

    struct blob_attr *tb[__DEV_MAX];
    blobmsg_parse(dev_policy, __DEV_MAX,
                  tb, blob_data(msg), blob_len(msg));

    if (!tb[DEV_STATS])
        return;

    struct blob_attr *st[__STATS_MAX];
    blobmsg_parse(stats_policy, __STATS_MAX,
                  st,
                  blobmsg_data(tb[DEV_STATS]),
                  blobmsg_len(tb[DEV_STATS]));

    if (st[STATS_RX])
        info->rx_bytes = blobmsg_get_u64(st[STATS_RX]);

    if (st[STATS_TX])
        info->tx_bytes = blobmsg_get_u64(st[STATS_TX]);
}
