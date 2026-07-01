// #include <cjson/cJSON.h>
#include "cJSON.h"
#include <libubus.h>

#include "tuyautils.h"
#include "tuya_cacert.h"
#include "logger.h"
#include "types.h"
#include "ubusutils.h"
#include "error_handler.h"

void on_connected(tuya_mqtt_context_t* context, void* user_data)
{
    log_i("Tuya connected.");
}

void on_disconnect(tuya_mqtt_context_t* context, void* user_data)
{
    log_i("Tuya disconnected.");
}

static int add_devices_to_json(cJSON *json, Response resp)
{
    cJSON *devices = cJSON_CreateArray();
    if (!devices)
        return MKJSON_ERR;

    for (int i = 0; i < resp.dev_count; i++) {
        cJSON *dev_obj = cJSON_CreateObject();

        cJSON_AddStringToObject(dev_obj, "port", resp.devices[i].port);
        cJSON_AddNumberToObject(dev_obj, "vid", resp.devices[i].vid);
        cJSON_AddNumberToObject(dev_obj, "pid", resp.devices[i].pid);

        cJSON_AddItemToArray(devices, dev_obj);
    }

    char *devices_str = cJSON_PrintUnformatted(devices);
    cJSON_Delete(devices);
    cJSON_AddStringToObject(json, "devs", devices_str);
    free(devices_str);

    return 0;
}

static int add_data_to_json(cJSON *json, Response resp)
{
    cJSON *data = cJSON_CreateObject();
    if (!data)
        return MKJSON_ERR;

    for (int i = 0; i < resp.data_count; i++)
        cJSON_AddNumberToObject(data, resp.data[i].name, resp.data[i].value);

    char *data_str = cJSON_PrintUnformatted(data);
    cJSON_Delete(data);
    cJSON_AddStringToObject(json, "data", data_str);
    free(data_str);

    return 0;
}

static int create_response_string(Response resp, char *buf, int buf_size)
{
    cJSON *json = cJSON_CreateObject();
    if (!json)
        return MKJSON_ERR;

    cJSON_AddNumberToObject(json, "ret", resp.ret);
    cJSON_AddStringToObject(json, "msg", resp.msg);
    if (resp.has_devices)
        if (add_devices_to_json(json, resp))
            return MKJSON_ERR;
    if (resp.has_data)
        if (add_data_to_json(json, resp))
            return MKJSON_ERR;
    
    char *json_str = cJSON_Print(json);
    strncpy(buf, json_str, buf_size);
    buf[buf_size - 1] = '\0';

    cJSON_Delete(json);
    free(json_str);

    return 0;
}

static int create_request(cJSON *msg, Request *req)
{
    memset(req, 0, sizeof(Request));

    cJSON *inputParams = cJSON_GetObjectItemCaseSensitive(msg, "inputParams");
    if (!cJSON_IsObject(inputParams))
        return REQUEST_ERR;

    cJSON *pin = cJSON_GetObjectItemCaseSensitive(inputParams, "pin");
    if (!cJSON_IsNumber(pin))
        return REQUEST_ERR;
    req->pin = pin->valueint;

    cJSON *port = cJSON_GetObjectItemCaseSensitive(inputParams, "port");
    if (!cJSON_IsString(port) || port->valuestring == NULL)
        return REQUEST_ERR;
    strncpy(req->port, port->valuestring, BUF_SIZE - 1);

    cJSON *model = cJSON_GetObjectItemCaseSensitive(inputParams, "model");
    if (cJSON_IsString(model) && model->valuestring != NULL) {
        strncpy(req->model, model->valuestring, BUF_SIZE - 1);
    } else {
        req->model[0] = '\0';
    }

    cJSON *sensor = cJSON_GetObjectItemCaseSensitive(inputParams, "sensor");
    if (cJSON_IsString(sensor) && sensor->valuestring != NULL) {
        strncpy(req->sensor, sensor->valuestring, BUF_SIZE - 1);
    } else {
        req->sensor[0] = '\0';
    }

    return 0;
}


static void handle_message(tuya_mqtt_context_t *tuya_ctx, struct ubus_context *ubus_ctx, const char *dev_id, cJSON *msg)
{
    uint32_t id;
    Request req;
    Response resp;
    char resp_string[8192];

    int ret = ubus_lookup_id(ubus_ctx, "esp_controller", &id);
    if (ret) {
        log_e("Couldn't find esp_controller in ubus");
        create_error_response(ESPUBUS_ERR, &resp);
        goto send;
    }

    char *action_name = msg->child->next->valuestring;

    if (strcmp(action_name, "devices")) {
        ret = create_request(msg, &req);
        if (ret) {
            log_e("Failed to create ubus request structure (likely missing port or pin)");
            create_error_response(ret, &resp);
            goto send;
        }
    }
    
    if (!strcmp(action_name, "devices")) {
        ret = action_devices(ubus_ctx, id, &resp);
    } else if (!strcmp(action_name, "on")) {
        ret = action_on(ubus_ctx, id, &resp, req);
    } else if (!strcmp(action_name, "off")) {
        ret = action_off(ubus_ctx, id, &resp, req);
    } else if (!strcmp(action_name, "get")) {
        ret = action_get(ubus_ctx, id, &resp, req);
    } else {
        log_i("Received unrecognized action from Tuya: %s", action_name);
        create_error_response(UNIDACT_ERR, &resp);
        goto send;
    }

    if (ret) {
        if (ret == GETACT_ERR)
            log_e("Call failed: missing model and/or sensor");
        else 
            log_e("Error calling ubus process");
        create_error_response(ret, &resp);
        goto send;
    }

send:
    ret = create_response_string(resp, resp_string, 8192);
    if (ret) {
        log_e("Error creating response message, response will not be sent");
        return;
    }

    tuyalink_thing_property_report(tuya_ctx, dev_id, resp_string);
}

void on_message(tuya_mqtt_context_t* context, void* user_data, const tuyalink_message_t* msg)
{
    if (msg->type != THING_TYPE_ACTION_EXECUTE)
        return;

    char *json_str = msg->data_string;
    cJSON *json = cJSON_Parse(json_str);
    if (!json) {
        log_e("Error parsing message JSON data, message will not be saved.");
        return;
    }

    struct ubus_context *ctx;
    ctx = ubus_connect(NULL);
    if (!ctx) {
        log_e("Failed to connect to ubus");
        cJSON_Delete(json);
        return;
    }

    char *actionName = json->child->next->valuestring;
    if (!actionName)
        goto cleanup;
    
    const char* deviceId = (const char*)user_data;
    
    handle_message(context, ctx, deviceId, json);
    
    goto cleanup;

cleanup:
    cJSON_Delete(json);
    ubus_free(ctx);
    return;
}

int tuya_connect(tuya_mqtt_context_t* client, const char *deviceId, const char *deviceSecret)
{
    int ret = tuya_mqtt_init(client, &(const tuya_mqtt_config_t) {
        .host = "m1.tuyacn.com",
        .port = 8883,
        .cacert = tuya_cacert_pem,
        .cacert_len = sizeof(tuya_cacert_pem),
        .device_id = deviceId,
        .device_secret = deviceSecret,
        .keepalive = 100,
        .timeout_ms = 2000,
        .on_connected = on_connected,
        .on_disconnect = on_disconnect,
        .on_messages = on_message,
        .user_data = (void*)deviceId
    });
    if (ret != 0)
        return ret;

    ret = tuya_mqtt_connect(client);
    if (ret != 0)
        return ret;

    return 0;
}