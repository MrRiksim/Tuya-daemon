#include "cJSON.h"
#include "types.h"

void add_networks_to_json(cJSON *json, NetworkInfo *nets, int count)
{
    cJSON *names = cJSON_CreateArray();
    cJSON *ips = cJSON_CreateArray();
    cJSON *netmasks = cJSON_CreateArray();
    cJSON *tx_bytes = cJSON_CreateArray();
    cJSON *rx_bytes = cJSON_CreateArray();

    for (int i = 0; i < count; i++) {
        cJSON_AddItemToArray(names, cJSON_CreateString(nets[i].name));
        cJSON_AddItemToArray(ips, cJSON_CreateString(nets[i].ip));
        cJSON_AddItemToArray(netmasks, cJSON_CreateString(nets[i].netmask));
        cJSON_AddItemToArray(tx_bytes, cJSON_CreateNumber((double)nets[i].tx_bytes));
        cJSON_AddItemToArray(rx_bytes, cJSON_CreateNumber((double)nets[i].rx_bytes));
    }

    cJSON_AddItemToObject(json, "interfaceNames", names);
    cJSON_AddItemToObject(json, "ipAddresses", ips);
    cJSON_AddItemToObject(json, "netmasks", netmasks);
    cJSON_AddItemToObject(json, "tDataAmounts", tx_bytes);
    cJSON_AddItemToObject(json, "rDataAmounts", rx_bytes);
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

