#ifndef SYSUTILS_H
#define SYSUTILS_H

#include "types.h"

#define MAX_INTERFACES 20

int get_network_info(NetworkInfo *list, int max_interfaces, struct ubus_context *ubus);
int handle_info_gather(MemoryInfo *mem, int *uptime, CPUInfo *usage, NetworkInfo *nets, int *net_count, struct ubus_context *ctx);
int make_time_str(char *buf, int bufsize);
int append_file(const char *file, const char *text);
void mask_to_string(int mask, char *out);

#endif