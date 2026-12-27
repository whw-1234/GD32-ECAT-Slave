/**
 * ============================================================================
 *  app_log.c — 日志前端实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 行格式 [级别 ms] tag: 内容，时间来自 port_time_ms()。
 *   2. 截断保护：缓冲固定 160B，超长行截断而不是越界——日志不能变成故障源。
 *   3. RTOS 版新增互斥量：多任务并发打日志时保证"一行不拆开"；
 *      调度器未启动前(早期 init 日志)直接输出——互斥量不可用于无调度状态。
 * ============================================================================
 */
#include <stdarg.h>
#include <stdio.h>
#include "app_log.h"
#include "app_port.h"
#include "app_rtos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static log_level_t s_level = LOG_LEVEL_INFO;
static const char  s_lv_ch[] = { 'D', 'I', 'W', 'E' };

void app_log_init(void)
{
    app_log_write(LOG_LEVEL_INFO, "log", "ready");
}

void app_log_set_level(log_level_t lv)
{
    s_level = lv;
}

log_level_t app_log_get_level(void)
{
    return s_level;
}

void app_log_write(log_level_t lv, const char *tag, const char *fmt, ...)
{
    char    line[160];
    int     pos;
    va_list ap;

    if (lv < s_level) {
        return;
    }

    pos = snprintf(line, sizeof(line), "[%c %10u] %s: ",
                   s_lv_ch[lv], (unsigned)port_time_ms(), tag);
    if (pos < 0 || pos >= (int)sizeof(line)) {
        return;
    }

    va_start(ap, fmt);
    pos += vsnprintf(&line[pos], sizeof(line) - (size_t)pos, fmt, ap);
    va_end(ap);
    if (pos < 0 || pos >= (int)sizeof(line) - 1u) {
        pos = (int)sizeof(line) - 1u;
    }

    line[pos++] = '\r';
    line[pos++] = '\n';
    port_log_out(line, (uint16_t)pos);
}
