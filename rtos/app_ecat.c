/**
 * ============================================================================
 *  app_ecat.c — EtherCAT 周期任务（RTOS 版）
 * ----------------------------------------------------------------------------
 *  两种触发模式（编译期开关 RTOS_ECAT_IRQ_MODE）:
 *    0 = 轮询模式(桩期): 5ms vTaskDelayUntil 自转，跑通全部业务逻辑
 *    1 = 中断模式(S4):   ESC IRQ 服务程序调 app_ecat_kick_from_isr()
 *        → 任务通知(Task Notification) → 周期对齐 ESC 事件
 *  为什么用任务通知而不是事件组/队列: 最轻(无内核对象分配)、最快(一次拷贝
 *  都没有)、专为"ISR 唤醒单个任务"这个场景而生。
 * ============================================================================
 */
#include <string.h>
#include "app_ecat.h"
#include "app_pimg.h"
#include "app_port.h"
#include "app_rtos.h"
#include "app_log.h"
#include "app_wdg.h"
#include "FreeRTOS.h"
#include "task.h"

#define RTOS_ECAT_IRQ_MODE   0          /* S4 接 ESC 后改 1 并补 EXTI 服务程序 */
#define ECAT_POLL_MS         5u         /* 桩期轮询周期 */

static TaskHandle_t s_this;

void app_ecat_cycle(void)
{
    uint8_t out[PIMG_OUT_SIZE] = {0};
    uint8_t in[PIMG_IN_SIZE];

    bool op_active = (port_ecat_al_state() == AL_OP) &&
                     !port_ecat_wd_expired();

    if (op_active)
    {
        port_ecat_get_outputs(out, PIMG_OUT_SIZE);
        pimg_apply_outputs(out);
    }
    else
    {
        pimg_apply_outputs(out);            /* 全 0 = 安全输出态 */
    }

    pimg_heartbeat_tick();
    pimg_collect_inputs(in);
    port_ecat_set_inputs(in, PIMG_IN_SIZE);
    app_wdg_notify(WDG_WHO_ECAT);
}

void app_ecat_task(void *pv)
{
    (void)pv;
    s_this = xTaskGetCurrentTaskHandle();
    TickType_t wake = xTaskGetTickCount();
    LOG_I("ecat", "task start, mode=%s", RTOS_ECAT_IRQ_MODE ? "IRQ" : "poll");

    for (;;)
    {
        if (RTOS_ECAT_IRQ_MODE)
        {
            /* 等铃: ESC IRQ 每周期叫一次；计数取整保持实时 */
            (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        }
        else
        {
            vTaskDelayUntil(&wake, pdMS_TO_TICKS(ECAT_POLL_MS));
        }
        app_ecat_cycle();
    }
}

/* --- ISR 接口: ESC IRQ 服务程序里调用（S4 起使用） --- */
void app_ecat_kick_from_isr(void)
{
    BaseType_t woken = pdFALSE;
    if (s_this != NULL)
    {
        vTaskNotifyGiveFromISR(s_this, &woken);
    }
    portYIELD_FROM_ISR(woken);
}
