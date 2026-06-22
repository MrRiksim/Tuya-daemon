#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

#include "types.h"

struct ubus_request;
struct blob_attr;

typedef struct {
    char device[IFNAMSIZ];
    NetworkInfo *info;
    struct ubus_context *ctx;
} IfaceCbData;

void ubus_mem_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_uptime_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_cpu_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_iface_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_dev_cb(struct ubus_request *req, int type, struct blob_attr *msg);

#endif