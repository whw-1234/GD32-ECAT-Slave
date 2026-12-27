/**
 * ============================================================================
 *  bsp_flash.h — 内部 Flash 参数区（GD32 FMC，扇区 11 = 0x080E0000, 128KB）
 * ----------------------------------------------------------------------------
 *  ⚠ GD32 FMC 与 STM32 FLASH 控制器"相近但不保证全兼容"——
 *    板测第一项: param_commit 掉电保持验证（ADR D16 风险表中风险最高项）。
 * ============================================================================
 */
#ifndef BSP_FLASH_H
#define BSP_FLASH_H

#include <stdbool.h>
#include <stdint.h>

#define BFLASH_BASE       0x080E0000u
#define BFLASH_SECTOR     CTL_SECTOR_NUMBER_11

void bsp_flash_param_read(uint32_t off, uint8_t *buf, uint32_t len);
bool bsp_flash_param_erase_all(void);
bool bsp_flash_param_write(uint32_t off, const uint8_t *buf, uint32_t len);

#endif /* BSP_FLASH_H */
