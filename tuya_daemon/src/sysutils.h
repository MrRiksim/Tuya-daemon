#ifndef SYSUTILS_H
#define SYSUTILS_H

#include "types.h"

#define MAX_INTERFACES 20

int get_net_stats(const char *iface, unsigned long long *rx, unsigned long long *tx);
int get_network_info(NetworkInfo *list, int max);
int handle_info_gather(MemoryInfo *mem, int *uptime, CPUInfo *usage, NetworkInfo *nets, int *net_count, struct ubus_context *ctx);
int make_time_str(char *buf, int bufsize);
int append_file(const char *file, const char *text);

#endif