#ifndef ARGUTILS_H
#define ARGUTILS_H

#include <argp.h>

#define ARG_STR_MAX_LEN 50

struct arguments {
    char deviceId[ARG_STR_MAX_LEN];
    char deviceSecret[ARG_STR_MAX_LEN];
    char productId[ARG_STR_MAX_LEN];
    int daemon;
};

int is_empty_string(const char *str);
error_t parse_opt(int key, char *arg, struct argp_state *state);

#endif