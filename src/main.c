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
struct arguments {
    char *deviceId;
    char *deviceSecret;
    char *productId;
    int daemon;
};

static struct argp_option options[] = {
    {"daemon", 'd', 0, 0, "Run as daemon (default: 0)"},
    {0}
};

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
    struct arguments *args = state->input;

    switch (key) {
        case 'd':
            args->daemon = 1;
            break;

        case ARGP_KEY_ARG:
            if (state->arg_num == 0)
                args->deviceId = arg;
            else if (state->arg_num == 1)
                args->deviceSecret = arg;
            else if (state->arg_num == 2)
                args->productId = arg;
            else
                argp_usage(state);
            break;

        case ARGP_KEY_END:
            if (state->arg_num < 3)
                argp_usage(state);
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

static struct argp argp = {
    options,
    parse_opt,
    "DEVICE_ID DEVICE_SECRET PRODUCT_ID"
};
// --- argp ---

int main(int argc, char *argv[]) {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGQUIT, sig_handler);

    log_init("tuya_daemon", LOG_CONS | LOG_PID | LOG_NDELAY, LOG_LOCAL0);

    struct arguments args = { .daemon = 0 };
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
            if (!retu) {
                log_e("Error sending data to Tuya");
                continue;
            }

            free(json_str);
        }
    } while (!term_flag);
 
    tuya_mqtt_disconnect(client);
    log_i("Daemon closing");
    log_close();

    return 0;
}