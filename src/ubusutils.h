#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

#include "types.h"

int action_devices(struct ubus_context *ctx, uint32_t id, Response *resp);
int action_on(struct ubus_context *ctx, uint32_t id, Response *resp, Request req);
int action_off(struct ubus_context *ctx, uint32_t id, Response *resp, Request req);
int action_get(struct ubus_context *ctx, uint32_t id, Response *resp, Request req);

#endif