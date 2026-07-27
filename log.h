#ifndef SS_LOG_H
#define SS_LOG_H

#define LOG_FILEPATH "./log"

typedef enum {
	LOG_INFO,
	LOG_WARN,
	LOG_ERR,
} log_level;

void log_init(void);

void log_write(log_level level, const char *fmt, ...);

#define LOG_WRITE_INFO(fmt, ...) log_write(LOG_INFO, fmt, ##__VA_ARGS__)

#endif /* SS_LOG_H */
