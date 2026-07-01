#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <argp.h>

#include "types.h"
#include "tuyautils.h"
#include "logger.h"
#include "argutils.h"

// --- Signal handling ---
static int term_flag = 0;

static void sig_handler(int signum) {
    term_flag = 1;
}
// --- Signal handling ---

// --- argp ---
static struct argp_option options[] = {
    {"device",  'i', "DEVICE_ID",     0, "Device ID"},
    {"secret",  's', "DEVICE_SECRET", 0, "Device Secret"},
    {"product", 'p', "PRODUCT_ID",    0, "Product ID"},
    {"daemon",  'd', 0,               0, "Run as daemon"},
    {0}
};

static struct argp argp = {
    options,
    parse_opt,
    0
};
// --- argp ---

int main(int argc, char *argv[]) {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGQUIT, sig_handler);

    log_init("tuya-esp-controller", LOG_CONS | LOG_PID | LOG_NDELAY, LOG_LOCAL0);

    struct arguments args = {0};
    argp_parse(&argp, argc, argv, 0, 0, &args);

    if (args.daemon) {
        if (daemon(0, 0)) {
            log_e("Failed to create daemon process");
            return 1;
        }
        log_i("Daemon process started");
    }

    tuya_mqtt_context_t client;
    int ret = tuya_connect(&client, args.deviceId, args.deviceSecret);
    if (ret != 0) {
        log_e("Couldn't connect to tuya, stopping daemon");
        return 1;
    }

    do {
        tuya_mqtt_loop(&client);
    } while (!term_flag);

    tuya_mqtt_disconnect(&client);
    tuya_mqtt_deinit(&client);
    log_i("Daemon closing");
    log_close();

    return 0;
}