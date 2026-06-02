#include "logger.h"
#include <stdarg.h>
#include <stdio.h>

static int min_level = LOG_ERR;

static void log_message(int level, const char *fmt, va_list args)
{
    if (level < min_level) return;

    syslog(level, fmt, args);
}

void log_init(const char *ident, int option, int facility)
{
    openlog(ident, option, facility);
}

void log_close()
{
    closelog();
}

void log_d(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_message(LOG_DEBUG, fmt, args);
    va_end(args);
}

void log_i(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_message(LOG_INFO, fmt, args);
    va_end(args);
}

void log_w(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_message(LOG_WARNING, fmt, args);
    va_end(args);
}

void log_e(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_message(LOG_ERR, fmt, args);
    va_end(args);
}