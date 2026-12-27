/**
 * ============================================================================
 *  port_stub.c — port 接口桩实现（驱动层未就位期间的替身）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 目的只有两个：APP 层可编译 + 状态机逻辑可走查；行为不真实。
 *   2. 驱动层完成后，删除本文件，换 bsp_port.c（真实实现）——APP 层零改动。
 *   3. 时间桩：每次调用 +1ms，只保证 APP 依赖的"单调递增"性质成立。
 * ============================================================================
 */
#include "app_port.h"

static uint32_t s_stub_ms;

uint32_t port_time_ms(void)
{
    return ++s_stub_ms;
}

bool port_key_pressed(uint8_t idx)
{
    (void)idx;
    return false;
}

void port_beep_set(bool on)
{
    (void)on;
}

void port_log_out(const char *data, uint16_t len)
{
    (void)data;
    (void)len;
}

/* --- 参数区桩: 两块 RAM，模拟可读写的非易失存储 --- */
static uint8_t s_slot[PARAM_SLOT_NUM][PARAM_SLOT_SIZE];

bool port_param_read_slot(uint8_t slot, uint8_t *buf, uint16_t len)
{
    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE) {
        return false;
    }
    for (uint16_t i = 0; i < len; i++) {
        buf[i] = s_slot[slot][i];
    }
    return true;
}

bool port_param_write_slot(uint8_t slot, const uint8_t *buf, uint16_t len)
{
    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE) {
        return false;
    }
    for (uint16_t i = 0; i < len; i++) {
        s_slot[slot][i] = buf[i];
    }
    return true;
}

/* --- EtherCAT 桩: 无 ESC -> AL_UNKNOWN、无看门狗超时、丢弃数据 --- */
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
