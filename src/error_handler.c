#include <string.h>
#include <libubus.h>

#include "error_handler.h"
#include "types.h"

void create_error_response(int code, Response *resp)
{
    resp->has_devices = 0;
    resp->has_data = 0;
    resp->ret = code;
    switch(code) {
    case ESPUBUS_ERR:
        strncpy(resp->msg, "Couldn't find esp controller in ubus", BUF_SIZE);
        break;
    
    case UNIDACT_ERR:
        strncpy(resp->msg, "Unidentified action", BUF_SIZE);
        break;

    case REQUEST_ERR:
        strncpy(resp->msg, "Failed to create ubus request structure (likely missing port or pin)", BUF_SIZE);
        break;
    
    case GETACT_ERR:
        strncpy(resp->msg, "Missing model and/or sensor", BUF_SIZE);
        break;

    case UBUS_STATUS_TIMEOUT:
        strncpy(resp->msg, "ubus timeout", BUF_SIZE);
        break;

    default:
        strncpy(resp->msg, "Unidentified error", BUF_SIZE);
    }
}