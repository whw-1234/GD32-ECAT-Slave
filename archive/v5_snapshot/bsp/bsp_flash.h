/**
 * ============================================================================
 *  bsp_flash.h — 内部 Flash 参数区驱动（扇区 11 尾部双槽）
 * ----------------------------------------------------------------------------
 *  布局（STM32F407VET6/GD32F407VET6 同为 512KB，扇区 11 = 0x080E0000, 128KB）:
 *    slot0: 0x080E0000 .. +255
 *    slot1: 0x080E0100 .. +255   （其余空间保留给 V7 黑匣子扩展）
 * ============================================================================
 */
#ifndef BSP_FLASH_H
#define BSP_FLASH_H

#include <stdbool.h>
#include <stdint.h>

#define BFLASH_BASE       0x080E0000u
#define BFLASH_SECTOR     11u

void bsp_flash_param_read(uint32_t off, uint8_t *buf, uint32_t len);
bool bsp_flash_param_erase_all(void);                                  /* 整扇区擦除 */
bool bsp_flash_param_write(uint32_t off, const uint8_t *buf, uint32_t len); /* 按字编程 */

#endif /* BSP_FLASH_H */
