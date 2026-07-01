#ifndef TUYA_UTILS_H
#define TUYA_UTILS_H

#include <tuya_error_code.h>
#include <tuya_log.h>
#include <tuyalink_core.h>

void on_connected(tuya_mqtt_context_t* context, void* user_data);
void on_disconnect(tuya_mqtt_context_t* context, void* user_data);
void on_message(tuya_mqtt_context_t* context, void* user_data, const tuyalink_message_t* msg);
int tuya_connect(tuya_mqtt_context_t* client, const char *deviceId, const char *deviceSecret);

#endif