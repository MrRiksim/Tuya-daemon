#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include "types.h"

void create_error_response(int code, Response *resp);

#define ESPUBUS_ERR -1
#define UNIDACT_ERR -2
#define REQUEST_ERR -3
#define GETACT_ERR -4
#define MKJSON_ERR -5

#endif