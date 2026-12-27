/**
 * ============================================================================
 *  bsp_port.c — port 接口的硬件真实现（纯硬件部分，GD32 SPL）
 * ----------------------------------------------------------------------------
 *  与 STM32 版逻辑一致，GPIO/Flash 调用换成 GD32 SPL。
 * ============================================================================
 */
#include <string.h>
#include "app_port.h"
#include "bsp_sys.h"
#include "bsp_uart.h"
#include "bsp_flash.h"
#include "board.h"
#include "gd32f4xx_gpio.h"

/* ---------------- 输入 ---------------- */
bool port_key_pressed(uint8_t idx)
{
    /* 按下=接地：读低为按下 */
    if (idx == 0u) {
        return gpio_input_bit_get(KEY1_PORT, KEY1_PIN) == RESET;
    }
    if (idx == 1u) {
        return gpio_input_bit_get(KEY2_PORT, KEY2_PIN) == RESET;
    }
    return false;
}

/* ---------------- 输出 ---------------- */
void port_beep_set(bool on)
{
    if (on) {
        gpio_bit_set(BUZZ_PORT, BUZZ_PIN);
    }
    else
    {
        gpio_bit_reset(BUZZ_PORT, BUZZ_PIN);
    }
}

/* ---------------- 参数区（内部 Flash 扇区 11 双槽） ---------------- */
#define SLOT_OFF(slot)  ((uint32_t)(slot) * PARAM_SLOT_SIZE)

bool port_param_read_slot(uint8_t slot, uint8_t *buf, uint16_t len)
{
    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE) {
        return false;
    }
    bsp_flash_param_read(SLOT_OFF(slot), buf, len);
    return true;
}

bool port_param_write_slot(uint8_t slot, const uint8_t *buf, uint16_t len)
{
    static uint8_t keep[PARAM_SLOT_SIZE];
    uint8_t other = (uint8_t)(slot ^ 1u);

    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE) {
        return false;
    }

    /* 1. 回读另一槽 -> 2. 整扇区擦 -> 3. 回写两槽（先其它后目标） */
    bsp_flash_param_read(SLOT_OFF(other), keep, PARAM_SLOT_SIZE);
    if (!bsp_flash_param_erase_all()) {
        return false;
    }
    if (!bsp_flash_param_write(SLOT_OFF(other), keep, PARAM_SLOT_SIZE)) {
        return false;
    }
    return bsp_flash_param_write(SLOT_OFF(slot), buf, len);
}
