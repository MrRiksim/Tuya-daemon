#ifndef TYPES_H
#define TYPES_H

#include <net/if.h>
#include <arpa/inet.h>

typedef struct {
    unsigned long total_ram;
    unsigned long free_ram;
} MemoryInfo;


typedef struct {
    char name[IFNAMSIZ];
    char ip[INET_ADDRSTRLEN];
    char netmask[INET_ADDRSTRLEN];
    unsigned long long rx_bytes;
    unsigned long long tx_bytes;
} NetworkInfo;

#endif