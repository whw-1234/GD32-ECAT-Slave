/**
 * ============================================================================
 *  bsp_flash.c — GD32 FMC 驱动实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 流程: fmc_unlock -> fmc_sector_erase(等 READY) -> fmc_word_program
 *      -> fmc_flag_clear(FMC_FLAG_END) -> fmc_lock。
 *   2. 擦写期间 CPU 停等(同一 bank 取指阻塞)——禁止在 EtherCAT 周期路径调用。
 * ============================================================================
 */
#include <string.h>
#include "bsp_flash.h"
#include "gd32f4xx_fmc.h"

void bsp_flash_param_read(uint32_t off, uint8_t *buf, uint32_t len)
{
    if (off + len > 128u * 1024u) {
        return;
    }
    memcpy(buf, (const void *)(BFLASH_BASE + off), len);
}

bool bsp_flash_param_erase_all(void)
{
    bool ok = false;
    fmc_unlock();
    fmc_flag_clear(FMC_FLAG_END);
    if (fmc_sector_erase(BFLASH_SECTOR) == FMC_READY) {
        ok = true;
    }
    fmc_flag_clear(FMC_FLAG_END);
    fmc_lock();
    return ok;
}

bool bsp_flash_param_write(uint32_t off, const uint8_t *buf, uint32_t len)
{
    bool ok = false;
    uint32_t words = (len + 3u) / 4u;

    if ((off % 4u) != 0u || off + words * 4u > 128u * 1024u) {
        return false;
    }

    fmc_unlock();
    ok = true;
    for (uint32_t i = 0; i < words && ok; i++)
    {
        uint32_t w;
        memcpy(&w, &buf[i * 4u], 4u);
        if (fmc_word_program(BFLASH_BASE + off + i * 4u, w) != FMC_READY) {
            ok = false;
        }
    }
    fmc_flag_clear(FMC_FLAG_END);
    fmc_lock();
    return ok;
}
