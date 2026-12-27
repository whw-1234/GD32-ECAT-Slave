/**
 * ============================================================================
 *  log.h — 日志前端：级别过滤 + 统一格式
 * ----------------------------------------------------------------------------
 *  要点: 前端只管"说什么/要不要说"，发送交给 bsp_uart。
 *        全项目统一从这里打日志，禁止直接调 bsp_uart_write。
 * ============================================================================
 */
#ifndef LOG_H
#define LOG_H

#include <stdint.h>

typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
} log_level_t;

void        log_init(void);
void        log_set_level(log_level_t lv);
log_level_t log_get_level(void);
void        log_write(log_level_t lv, const char *tag, const char *fmt, ...)
                 __attribute__((format(printf, 3, 4)));

#define LOG_D(tag, ...) log_write(LOG_LEVEL_DEBUG, tag, __VA_ARGS__)
#define LOG_I(tag, ...) log_write(LOG_LEVEL_INFO,  tag, __VA_ARGS__)
#define LOG_W(tag, ...) log_write(LOG_LEVEL_WARN,  tag, __VA_ARGS__)
#define LOG_E(tag, ...) log_write(LOG_LEVEL_ERROR, tag, __VA_ARGS__)

#endif /* LOG_H */
