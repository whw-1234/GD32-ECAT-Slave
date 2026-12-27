/**
 * ============================================================================
 *  app_wdg.c — RTOS 看门狗策略实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 死线算法：notify 时刷新该来源的死线(当前+2s)；喂狗任务每 200ms
 *      检查所有来源死线都在未来才喂。比"每轮收活性位"更抗抖动
 *      （TaskApp 1s 才报一次平安也不会误复位）。
 *   2. 喂狗任务优先级最低——高优任务卡死反而饿死它，正好触发复位。
 * ============================================================================
 */
#include "app_wdg.h"
#include "bsp_wdg.h"
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"

static TickType_t s_deadline[WDG_WHO_NUM];

void app_wdg_init(void)
{
    TickType_t now = xTaskGetTickCount();
    for (uint32_t i = 0; i < WDG_WHO_NUM; i++)
    {
        s_deadline[i] = now;                    /* 起步宽松：启动期不误咬 */
    }
}

void app_wdg_notify(uint8_t who)
{
    if (who < WDG_WHO_NUM)
    {
        s_deadline[who] = xTaskGetTickCount() + pdMS_TO_TICKS(2000u);
    }
}

void app_wdg_task(void *pv)
{
    (void)pv;
    TickType_t wake = xTaskGetTickCount();

    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(200u));

        bool all_alive = true;
        TickType_t now = xTaskGetTickCount();
        for (uint32_t i = 0; i < WDG_WHO_NUM; i++)
        {
            if ((int32_t)(now - s_deadline[i]) >= 0)
            {
                all_alive = false;              /* 死线已过 */
            }
        }
        if (all_alive)
        {
            bsp_wdg_feed();
        }
        /* 有来源超期 -> 不喂 -> FWDGT 3s 硬件复位 */
    }
}
