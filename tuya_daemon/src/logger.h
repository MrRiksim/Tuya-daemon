#ifndef LOGGER_H
#define LOGGER_H

#include <syslog.h>

void log_init(const char *ident, int option, int facility);
void log_close(void);

void log_d(const char *fmt, ...);
void log_i(const char *fmt, ...);
void log_w(const char *fmt, ...);
void log_e(const char *fmt, ...);

#endif