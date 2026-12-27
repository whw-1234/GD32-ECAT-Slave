/**
 * ============================================================================
 *  app_wdg.h — RTOS 看门狗策略：关键任务活性位 + 喂狗任务
 * ----------------------------------------------------------------------------
 *  规则: TaskECat / TaskApp 各自定期调 app_wdg_notify() 报平安；
 *        喂狗任务每 200ms 检查"2s 内都报过平安"才喂——任一关键任务卡死，
 *        FWDGT 3s 超时硬件复位。喂狗权不下放给任何业务任务。
 * ============================================================================
 */
#ifndef APP_WDG_H
#define APP_WDG_H

#include <stdint.h>

#define WDG_WHO_ECAT   0u
#define WDG_WHO_APP    1u
#define WDG_WHO_NUM    2u

void app_wdg_init(void);
void app_wdg_notify(uint8_t who);       /* 各关键任务报平安 */
void app_wdg_task(void *pv);            /* 喂狗任务（app_rtos_main 建表） */

#endif /* APP_WDG_H */
