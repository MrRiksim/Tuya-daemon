#ifndef JSONUTILS_H
#define JSONUTILS_H

#include <cjson/cJSON.h>
#include "types.h"

void add_networks_to_json(cJSON *json, NetworkInfo *nets, int count);
char *create_json_string(MemoryInfo mem, int uptime, NetworkInfo *nets, int net_count, CPUInfo usage);

#endif