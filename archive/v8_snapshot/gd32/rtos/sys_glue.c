/**
 * ============================================================================
 *  sys_glue.c — RTOS 架构的 port 补全（时间源/日志口/临界区）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 时间源 = xTaskGetTickCount（FreeRTOS 1ms tick；SysTick 已归内核）。
 *   2. 日志行原子：互斥量包住 UART 发送；**调度器未启动时不得碰互斥量**
 *      （上电早期 init 日志走无锁直发——这是 RTOS+日志的经典坑）。
 *   3. 临界区 = taskENTER/EXIT_CRITICAL（可嵌套，数值优先级由配置约束）。
 * ============================================================================
 */
#include "app_port.h"
#include "bsp_sys.h"
#include "bsp_uart.h"
#include "app_rtos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

uint32_t sys_time_ms(void)
{
    return (uint32_t)xTaskGetTickCount();
}

void sys_tick_inc(void)
{
    /* RTOS 版时间源是任务 tick，此接口仅为 bsp_sys.h 完整性保留（裸机版用） */
}

uint32_t port_time_ms(void)
{
    return sys_time_ms();
}

void port_log_out(const char *data, uint16_t len)
{
    if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING)
    {
        if (xSemaphoreTake(app_rtos_mtx_log(), pdMS_TO_TICKS(50)) == pdTRUE)
        {
            bsp_uart_write((const uint8_t *)data, len);
            (void)xSemaphoreGive(app_rtos_mtx_log());
        }
    }
    else
    {
        bsp_uart_write((const uint8_t *)data, len);
    }
}

void port_crit_enter(void)
{
    taskENTER_CRITICAL();
}

void port_crit_exit(void)
{
    taskEXIT_CRITICAL();
}
