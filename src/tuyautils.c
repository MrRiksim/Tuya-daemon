#include "tuyautils.h"
#include "tuya_cacert.h"
#include "sysutils.h"
#include "logger.h"

void on_connected(tuya_mqtt_context_t* context, void* user_data)
{
    log_i("Tuya connected.");
}

void on_disconnect(tuya_mqtt_context_t* context, void* user_data)
{
    log_i("Tuya disconnected.");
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

    char *actionName = json->child->next->valuestring;
    if (!actionName || strcmp(actionName, "saveText"))
        goto cleanup;

    log_i("Saving message received from Tuya: id:%s, type:%d, code:%d", msg->msgid, msg->type, msg->code);
    
    char *data = json->child->child->valuestring;
    if (!data) {
        log_e("Error getting string from message JSON data, message will not be saved.");
        goto cleanup;
    }

    char timebuf[32];
    int ret = make_time_str(timebuf, sizeof(timebuf));
    if (ret < 0) {
        log_e("Error parsing time, message will not be saved.");
        goto cleanup;
    }

    char buf[1056];
    strcpy(buf, timebuf);
    strncat(buf, data, 1024);

    ret = append_file("/tmp/tuya_action.log", buf);
    if (ret < 0)
        log_e("Error appending log file, message will not be saved.");

    goto cleanup;

cleanup:
    cJSON_Delete(json);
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
        .on_messages = on_message
    });
    if (ret != 0)
        return ret;

    ret = tuya_mqtt_connect(client);
    if (ret != 0)
        return ret;

    return 0;
}