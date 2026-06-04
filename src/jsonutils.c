#include <stdlib.h>

#include "cJSON.h"
#include "types.h"

void add_networks_to_json(cJSON *json, NetworkInfo *nets, int count)
{
    cJSON *interfaces = cJSON_CreateArray();

    for (int i = 0; i < count; i++) {
        cJSON *iface_obj = cJSON_CreateObject();

        cJSON_AddStringToObject(iface_obj, "name", nets[i].name);
        cJSON_AddStringToObject(iface_obj, "ipAddress", nets[i].ip);
        cJSON_AddStringToObject(iface_obj, "netmask", nets[i].netmask);

        cJSON_AddNumberToObject(iface_obj, "txBytes", (double)nets[i].tx_bytes);
        cJSON_AddNumberToObject(iface_obj, "rxBytes", (double)nets[i].rx_bytes);

        cJSON_AddItemToArray(interfaces, iface_obj);
    }

    char *interfaces_str = cJSON_PrintUnformatted(interfaces);
    cJSON_Delete(interfaces);
    cJSON_AddStringToObject(json, "interfaces", interfaces_str);
    free(interfaces_str);
}


char *create_json_string(MemoryInfo mem, int uptime, NetworkInfo *nets, int net_count, float usage)
{
    cJSON *json = cJSON_CreateObject();
    if (!json)
        return NULL;

    cJSON_AddNumberToObject(json, "totalRam", mem.total_ram);
    cJSON_AddNumberToObject(json, "freeRam", mem.free_ram);
    cJSON_AddNumberToObject(json, "uptime", uptime);
    add_networks_to_json(json, nets, net_count);
    cJSON_AddNumberToObject(json, "cpuUsage", usage);

    char *json_str = cJSON_Print(json);

    cJSON_Delete(json);

    return json_str;
}

