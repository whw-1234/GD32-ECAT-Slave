/**
 * ============================================================================
 *  port_ecat_stub.c — port_ecat 四接口的 V4 占位实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. ESC(LAN9252) 尚未接入（V5 的 esc_hw 替换本文件），但 app_ecat 周期
 *      任务需要它能"安全地跑"：AL 状态=UNKNOWN(非OP) → 输出恒安全值0，
 *      输入照填、看门狗不超时——这正是 V3 走查过的安全输出态路径。
 *   2. 替换纪律：V5 删除本文件，esc_hw 实现同名四函数，common 层零改动。
 * ============================================================================
 */
#include "app_port.h"

void port_ecat_get_outputs(uint8_t *buf, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++) {
        buf[i] = 0u;
    }
}

void port_ecat_set_inputs(const uint8_t *buf, uint16_t len)
{
    (void)buf;
    (void)len;
}

port_al_state_t port_ecat_al_state(void)
{
    return AL_UNKNOWN;
}

bool port_ecat_wd_expired(void)
{
    return false;
}
