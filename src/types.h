#ifndef TYPES_H
#define TYPES_H

#define BUF_SIZE 256
#define MAX_DEV 20
#define MAX_RESP_DATA 20
#define MAX_RESP_DATA_NAME_LEN 20

struct ubus_context;

typedef struct {
    char port[BUF_SIZE];
    int pin;
    char model[BUF_SIZE];
    char sensor[BUF_SIZE];
} Request;

typedef struct {
    int ret;
    char msg[BUF_SIZE];

    int has_devices;
    struct {
        char port[BUF_SIZE];
        int vid;
        int pid;
    } devices[MAX_DEV];
    int dev_count;

    int has_data;
    struct {
        char name[MAX_RESP_DATA_NAME_LEN];
        double value;
    } data[MAX_RESP_DATA];
    int data_count;
} Response;

#endif