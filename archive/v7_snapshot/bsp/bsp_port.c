/**
 * ============================================================================
 *  bsp_port.c — port 接口的硬件真实现（纯硬件部分）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 本文件替换两版的 port_stub.c：时间/临界区/日志输出属"调度上下文相关"，
 *      在 bare/rtos 的 sys_glue.c；此处只做按键/蜂鸣/参数区三件纯硬件事。
 *   2. 参数区落在内部 Flash 扇区 11 尾部：双槽各 256B；写槽流程 =
 *      回读另一槽 -> 整扇区擦除 -> 回写两槽（见 port_param_write_slot）。
 *      **Flash 擦写期间 CPU 停等(取指阻塞)——禁止在 EtherCAT 周期路径调用**，
 *      只允许后台/TaskApp 上下文 commit。
 * ============================================================================
 */
#include <string.h>
#include "app_port.h"
#include "bsp_sys.h"
#include "bsp_uart.h"
#include "bsp_flash.h"
#include "board.h"

/* ---------------- 输入 ---------------- */
bool port_key_pressed(uint8_t idx)
{
    /* 按下=接地：读低为按下 */
    if (idx == 0u)
    {
        return HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_RESET;
    }
    if (idx == 1u)
    {
        return HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET;
    }
    return false;
}

/* ---------------- 输出 ---------------- */
void port_beep_set(bool on)
{
    HAL_GPIO_WritePin(BUZZ_PORT, BUZZ_PIN, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/* ---------------- 参数区（内部 Flash 扇区 11 双槽） ---------------- */
#define SLOT_OFF(slot)  ((uint32_t)(slot) * PARAM_SLOT_SIZE)

bool port_param_read_slot(uint8_t slot, uint8_t *buf, uint16_t len)
{
    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE)
    {
        return false;
    }
    bsp_flash_param_read(SLOT_OFF(slot), buf, len);
    return true;
}

bool port_param_write_slot(uint8_t slot, const uint8_t *buf, uint16_t len)
{
    static uint8_t keep[PARAM_SLOT_SIZE];       /* 另一槽内容（回写保数据） */
    uint8_t other = (uint8_t)(slot ^ 1u);

    if (slot >= PARAM_SLOT_NUM || len > PARAM_SLOT_SIZE)
    {
        return false;
    }

    /* 1. 回读另一槽 -> 2. 整扇区擦 -> 3. 回写两槽（先其它后目标） */
    bsp_flash_param_read(SLOT_OFF(other), keep, PARAM_SLOT_SIZE);
    if (!bsp_flash_param_erase_all())
    {
        return false;
    }
    if (!bsp_flash_param_write(SLOT_OFF(other), keep, PARAM_SLOT_SIZE))
    {
        return false;
    }
    return bsp_flash_param_write(SLOT_OFF(slot), buf, len);
}
