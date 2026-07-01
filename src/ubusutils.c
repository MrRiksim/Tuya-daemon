#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include <stdio.h>

#include "types.h"
#include "error_handler.h"

enum {
    RESP_RET,
    RESP_MSG,
    RESP_DEVICES,
    RESP_DATA,
    __RESP_MAX
};

static const struct blobmsg_policy resp_policy[__RESP_MAX] = {
    [RESP_RET]     = { "ret", BLOBMSG_TYPE_INT32 },
    [RESP_MSG]     = { "msg", BLOBMSG_TYPE_STRING },
    [RESP_DEVICES] = { "devices", BLOBMSG_TYPE_ARRAY },
    [RESP_DATA]    = { "data", BLOBMSG_TYPE_TABLE },
};

enum {
    DEV_PORT,
    DEV_VID,
    DEV_PID,
    __DEV_MAX
};

static const struct blobmsg_policy dev_policy[] = {
    [DEV_PORT] = { "port", BLOBMSG_TYPE_STRING },
    [DEV_VID]  = { "vid", BLOBMSG_TYPE_INT32 },
    [DEV_PID]  = { "pid", BLOBMSG_TYPE_INT32 },
};

static void ubus_response_cb(struct ubus_request *req,
                      int type,
                      struct blob_attr *msg)
{
    Response *res = (Response *)req->priv;

    struct blob_attr *tb[__RESP_MAX];
    memset(tb, 0, sizeof(tb));

    blobmsg_parse(resp_policy, __RESP_MAX, tb,
                  blob_data(msg), blob_len(msg));

    /* --- ret --- */
    if (tb[RESP_RET])
        res->ret = blobmsg_get_u32(tb[RESP_RET]);

    /* --- msg --- */
    if (tb[RESP_MSG]) {
        snprintf(res->msg, BUF_SIZE, "%s",
                 blobmsg_get_string(tb[RESP_MSG]));
    }

    /* --- devices --- */
    if (tb[RESP_DEVICES]) {
        res->has_devices = 1;
        res->dev_count = 0;

        struct blob_attr *cur;
        int rem;

        blobmsg_for_each_attr(cur, tb[RESP_DEVICES], rem) {
            if (res->dev_count >= MAX_DEV)
                break;

            struct blob_attr *d[__DEV_MAX];

            blobmsg_parse(dev_policy, __DEV_MAX, d,
                          blobmsg_data(cur),
                          blobmsg_len(cur));

            if (d[DEV_PORT])
                snprintf(res->devices[res->dev_count].port,
                         BUF_SIZE, "%s",
                         blobmsg_get_string(d[DEV_PORT]));

            if (d[DEV_VID])
                res->devices[res->dev_count].vid =
                    blobmsg_get_u32(d[DEV_VID]);

            if (d[DEV_PID])
                res->devices[res->dev_count].pid =
                    blobmsg_get_u32(d[DEV_PID]);

            res->dev_count++;
        }
    } else 
        res->has_devices = 0;

    /* --- data --- */
    if (tb[RESP_DATA]) {
        res->has_data = 1;
        res->data_count = 0;

        struct blob_attr *cur;
        int rem;

        blobmsg_for_each_attr(cur, tb[RESP_DATA], rem) {
            if (res->data_count >= MAX_RESP_DATA)
                break;

            const char *key = blobmsg_name(cur);
            int type = blobmsg_type(cur);

            /* Only accept numeric values */
            if (type == BLOBMSG_TYPE_DOUBLE || type == BLOBMSG_TYPE_INT32 ||
                type == BLOBMSG_TYPE_INT64) {

                /* name */
                snprintf(res->data[res->data_count].name,
                        MAX_RESP_DATA_NAME_LEN,
                        "%s", key);

                /* value */
                if (type == BLOBMSG_TYPE_DOUBLE)
                    res->data[res->data_count].value =
                        blobmsg_get_double(cur);
                else
                    res->data[res->data_count].value =
                        (double)blobmsg_get_u64(cur);

                res->data_count++;
            }
        }
    } else 
        res->has_data = 0;
}

int action_devices(struct ubus_context *ctx, uint32_t id, Response *resp)
{
    struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    int ret = ubus_invoke(ctx, id, "devices", b.head, ubus_response_cb, resp, 5000);
    if (ret == 0)
        strncpy(resp->msg, "Got devices successfully", BUF_SIZE);

    blob_buf_free(&b);

    return ret;
}

int action_on(struct ubus_context *ctx, uint32_t id, Response *resp, Request req)
{
    struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "port", req.port);
    blobmsg_add_u32(&b, "pin", req.pin);

    int ret = ubus_invoke(ctx, id, "on", b.head, ubus_response_cb, resp, 5000);

    blob_buf_free(&b);

    return ret;
}

int action_off(struct ubus_context *ctx, uint32_t id, Response *resp, Request req)
{
    struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "port", req.port);
    blobmsg_add_u32(&b, "pin", req.pin);

    int ret = ubus_invoke(ctx, id, "off", b.head, ubus_response_cb, resp, 5000);

    blob_buf_free(&b);

    return ret;
}

int action_get(struct ubus_context *ctx, uint32_t id, Response *resp, Request req)
{
    if (req.model[0] == '\0' || req.sensor[0] == '\0')
        return GETACT_ERR;

    struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "port", req.port);
    blobmsg_add_u32(&b, "pin", req.pin);
    blobmsg_add_string(&b, "model", req.model);
    blobmsg_add_string(&b, "sensor", req.sensor);

    int ret = ubus_invoke(ctx, id, "get", b.head, ubus_response_cb, resp, 5000);

    blob_buf_free(&b);

    return ret;
}