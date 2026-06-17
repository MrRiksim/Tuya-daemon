#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

struct ubus_request;
struct blob_attr;

void ubus_mem_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_uptime_cb(struct ubus_request *req, int type, struct blob_attr *msg);
void ubus_cpu_cb(struct ubus_request *req, int type, struct blob_attr *msg);

#endif