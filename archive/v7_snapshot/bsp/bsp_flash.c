/**
 * ============================================================================
 *  bsp_flash.c — 内部 Flash 参数区驱动实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 按字(32bit)编程：FLASH_TYPEPROGRAM_WORD；写前无需预擦（NOR 可 1->0，
 *       但整体流程仍是"先擦后写"，擦除由 erase_all 统一做）。
 *   2. 电压范围 VOLTAGE_RANGE_3 (2.7~3.6V)；等待状态已在 bsp_clock 配 5WS。
 *   3. GD32 注意项：寄存器与 F407 兼容，若实测编程异常，查 GD32 FMC 手册
 *      的等待周期/解锁序列差异 —— 已列入 GD32 差异清单。
 * ============================================================================
 */
#include <string.h>
#include "bsp_flash.h"
#include "stm32f4xx_hal.h"

void bsp_flash_param_read(uint32_t off, uint8_t *buf, uint32_t len)
{
    if (off + len > 128u * 1024u)
    {
        return;
    }
    memcpy(buf, (const void *)(BFLASH_BASE + off), len);
}

bool bsp_flash_param_erase_all(void)
{
    FLASH_EraseInitTypeDef ei;
    uint32_t err = 0u;
    bool ok = false;

    if (HAL_FLASH_Unlock() == HAL_OK)
    {
        ei.TypeErase    = FLASH_TYPEERASE_SECTORS;
        ei.Banks        = FLASH_BANK_1;
        ei.Sector       = BFLASH_SECTOR;
        ei.NbSectors    = 1u;
        ei.VoltageRange = FLASH_VOLTAGE_RANGE_3;
        ok = (HAL_FLASHEx_Erase(&ei, &err) == HAL_OK);
        (void)HAL_FLASH_Lock();
    }
    return ok;
}

bool bsp_flash_param_write(uint32_t off, const uint8_t *buf, uint32_t len)
{
    bool ok = false;
    uint32_t words = (len + 3u) / 4u;           /* 不足一字补齐（源缓冲按字对齐读） */

    if ((off % 4u) != 0u || off + words * 4u > 128u * 1024u)
    {
        return false;
    }

    if (HAL_FLASH_Unlock() == HAL_OK)
    {
        ok = true;
        for (uint32_t i = 0; i < words && ok; i++)
        {
            uint32_t w;
            memcpy(&w, &buf[i * 4u], 4u);       /* 缓冲可能非 4 对齐，经栈中转 */
            if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                                  BFLASH_BASE + off + i * 4u, w) != HAL_OK) {
                ok = false;
            }
        }
        (void)HAL_FLASH_Lock();
    }
    return ok;
}
