/**
 * ============================================================================
 *  log.c — 日志前端实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 行格式: [级别首字母][ms] tag: 内容 —— 时间来自 HAL_GetTick()，
 *      按键/事件发生先后可对齐到毫秒，联调时非常有用。
 *   2. 级别低于 log_set_level 设定值的直接丢弃（编译不开优化也成立，
 *      运行时可改级别，不需要重新烧录——现场排障就是靠这个）。
 * ============================================================================
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "log.h"
#include "bsp_uart.h"

static log_level_t s_level = LOG_LEVEL_INFO;

static const char s_lv_char[] = { 'D', 'I', 'W', 'E' };

void log_init(void)
{
    log_write(LOG_LEVEL_INFO, "log", "log ready");
}

void log_set_level(log_level_t lv)
{
    s_level = lv;
}

log_level_t log_get_level(void)
{
    return s_level;
}

void log_write(log_level_t lv, const char *tag, const char *fmt, ...)
{
    char    line[160];
    int     pos;
    va_list ap;

    if (lv < s_level) {
        return;
    }

    pos = snprintf(line, sizeof(line), "[%c %10u] %s: ",
                   s_lv_char[lv], (unsigned)HAL_GetTick(), tag);
    if (pos < 0 || pos >= (int)sizeof(line)) {
        return;
    }

    va_start(ap, fmt);
    pos += vsnprintf(&line[pos], sizeof(line) - (size_t)pos, fmt, ap);
    va_end(ap);
    if (pos < 0 || pos >= (int)sizeof(line) - 1u) {
        pos = (int)sizeof(line) - 1u;       /* 截断保护 */
    }

    line[pos++] = '\r';
    line[pos++] = '\n';
    bsp_uart_write((const uint8_t *)line, (uint16_t)pos);
}
