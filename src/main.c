#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <argp.h>

#include "types.h"
#include "error_codes.h"
#include "sysutils.h"
#include "tuyautils.h"
#include "jsonutils.h"
#include "logger.h"
#include "argutils.h"

#define SEND_PERIOD_SEC 60
#define MAX_INTERFACES 20

tuya_mqtt_context_t client_instance;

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

    log_init("tuya_daemon", LOG_CONS | LOG_PID | LOG_NDELAY, LOG_LOCAL0);

    struct arguments args = {0};
    argp_parse(&argp, argc, argv, 0, 0, &args);

    const char *deviceId = args.deviceId;
    const char *deviceSecret = args.deviceSecret;
    // const char *productId = args.productId;

    if (args.daemon) {
        if (daemon(0, 0)) {
            log_e("Failed to create daemon process");
            return 1;
        }
        log_i("Daemon process started");
    }

    tuya_mqtt_context_t* client = &client_instance;
    int ret = tuya_connect(client, deviceId, deviceSecret);
    if (ret != 0) {
        log_e("Couldn't connect to tuya, stopping daemon\n");
        return 1;
    }

    time_t last_send = 0;

    do {
        tuya_mqtt_loop(client);

        time_t now = time(NULL);

        if (now - last_send >= SEND_PERIOD_SEC && !term_flag) {
            last_send = now;

            MemoryInfo mem;
            int uptime = 0;
            NetworkInfo nets[MAX_INTERFACES]; int net_count;
            float usage;

            int retu = handle_info_gather(&mem, &uptime, &usage, nets, &net_count);
            if (retu != 0)
                continue;

            char *json_str = create_json_string(mem, uptime, nets, net_count, usage);
            if (!json_str) {
                log_e("Error creating JSON string");
                continue;
            }

            retu = tuyalink_thing_property_report(client, deviceId, json_str);
            if (!retu)
                log_e("Error sending data to Tuya");

            free(json_str);
        }
    } while (!term_flag);

    tuya_mqtt_disconnect(client);
    tuya_mqtt_deinit(client);
    log_i("Daemon closing");
    log_close();

    return 0;
}