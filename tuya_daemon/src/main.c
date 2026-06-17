#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <argp.h>
#include <libubus.h>

#include "types.h"
#include "error_codes.h"
#include "sysutils.h"
#include "tuyautils.h"
#include "jsonutils.h"
#include "logger.h"
#include "argutils.h"

#define SEND_PERIOD_SEC 60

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

    if (args.daemon) {
        if (daemon(0, 0)) {
            log_e("Failed to create daemon process");
            return 1;
        }
        log_i("Daemon process started");
    }

    struct ubus_context *ctx;
    ctx = ubus_connect(NULL);
    if (!ctx) {
        log_e("Failed to connect to ubus");
        return 1;
    }

    tuya_mqtt_context_t client;
    int ret = tuya_connect(&client, args.deviceId, args.deviceSecret);
    if (ret != 0) {
        log_e("Couldn't connect to tuya, stopping daemon");
        ubus_free(ctx);
        return 1;
    }

    time_t last_send = 0;

    do {
        tuya_mqtt_loop(&client);

        time_t now = time(NULL);

        if (now - last_send < SEND_PERIOD_SEC || term_flag)
            continue;

        last_send = now;

        MemoryInfo mem;
        int uptime = 0;
        NetworkInfo nets[MAX_INTERFACES]; int net_count;
        CPUInfo usage;

        int retu = handle_info_gather(&mem, &uptime, &usage, nets, &net_count, ctx);
        if (retu)
            continue;

        char *json_str = create_json_string(mem, uptime, nets, net_count, usage);
        if (!json_str) {
            log_e("Error creating JSON string");
            continue;
        }

        retu = tuyalink_thing_property_report(&client, args.deviceId, json_str);
        if (!retu)
            log_e("Error sending data to Tuya");

        free(json_str);
    } while (!term_flag);

    tuya_mqtt_disconnect(&client);
    tuya_mqtt_deinit(&client);
    ubus_free(ctx);
    log_i("Daemon closing");
    log_close();

    return 0;
}