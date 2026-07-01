#include <argp.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#include "argutils.h"

int is_empty_string(const char *str) {
    if (!str) return 1;

    while (*str) {
        if (!isspace((unsigned char)*str))
            return 0;
        
        str++;
    }

    return 1;
}

error_t parse_opt(int key, char *arg, struct argp_state *state) {
    struct arguments *args = state->input;

    switch (key) {
        case 'i':
            strncpy(args->deviceId, arg, ARG_STR_MAX_LEN);
            args->deviceId[ARG_STR_MAX_LEN - 1] = '\0';
            break;

        case 's':
            strncpy(args->deviceSecret, arg, ARG_STR_MAX_LEN);
            args->deviceSecret[ARG_STR_MAX_LEN - 1] = '\0';
            break;

        case 'p':
            strncpy(args->productId, arg, ARG_STR_MAX_LEN);
            args->productId[ARG_STR_MAX_LEN - 1] = '\0';
            break;

        case 'd':
            args->daemon = 1;
            break;

        case ARGP_KEY_END:
            if (args->deviceId[0] == '\0' || args->deviceSecret[0] == '\0' || args->productId[0] == '\0')
                argp_error(state, "Error: Device ID, Secret, and Product ID are required");
                

            if (is_empty_string(args->deviceId) || is_empty_string(args->deviceSecret) || is_empty_string(args->productId))
                argp_error(state, "Arguments cannot be empty or whitespace only");
            
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }
    return 0;
}