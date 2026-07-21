#ifndef SS_LOG_H
#define SS_LOG_H

#define LOG_FILEPATH "./log"

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERR,
} log_level;

void log_init(void);

void log_write(log_level level, const char* fmt, ...);

#endif /* SS_LOG_H */
