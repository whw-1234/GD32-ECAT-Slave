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
