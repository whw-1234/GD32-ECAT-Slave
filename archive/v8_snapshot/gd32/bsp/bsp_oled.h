/**
 * ============================================================================
 *  bsp_oled.h — SSD1306 OLED（I2C2: PB10=SCL2 PB11=SDA2，注意是 STM32 命名 I2C2）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 只做"状态页"显示：AL 状态/错误位图/心跳/版本——现场一眼看懂，不做花活。
 *   2. 刷新由后台任务调用（裸机: 100ms 任务；RTOS: 低优先级任务），
 *      **显示永不抢占 EtherCAT 周期**（实时纪律）。
 * ============================================================================
 */
#ifndef BSP_OLED_H
#define BSP_OLED_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint8_t  al_state;          /* ESC AL Status 码(1/2/4/8) */
    uint8_t  app_state;         /* app_state_t */
    uint8_t  err_mask;
    uint8_t  heartbeat;
    uint16_t wd_ok_ms;          /* 主站连接健康度示意(1=OK) */
} oled_info_t;

void bsp_oled_init(void);
void bsp_oled_show(const oled_info_t *info);    /* 阻塞 I2C，几十 ms 量级 */

#endif /* BSP_OLED_H */
