#ifndef SYSUTILS_H
#define SYSUTILS_H

#include "types.h"

#define MAX_INTERFACES 20

int get_memory_info(MemoryInfo **mem);
int get_uptime_info(int **up);
int get_net_stats(const char *iface, unsigned long long *rx, unsigned long long *tx);
int get_network_info(NetworkInfo *list, int max);
int read_cpu_stats(unsigned long long *total, unsigned long long *idle);
int get_cpu_usage(float **usage);
int handle_info_gather(MemoryInfo *mem, int *uptime, float *usage, NetworkInfo *nets, int *net_count);
int make_time_str(char *buf, int bufsize);
int append_file(const char *file, const char *text);

#endif