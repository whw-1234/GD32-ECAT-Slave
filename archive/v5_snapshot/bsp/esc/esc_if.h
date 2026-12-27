/**
 * ============================================================================
 *  esc_if.h — ESC 寄存器访问接口（common 协议栈 ← bsp 驱动的分界线）
 * ----------------------------------------------------------------------------
 *  要点: common/ecat_slv.c 只认本接口，不碰 SPI——换 ESC/换 PDI 方式时
 *        只重写 bsp/esc/esc_hw.c。地址为 EtherCAT 寄存器空间（0x0000~0x0FFF）。
 * ============================================================================
 */
#ifndef ESC_IF_H
#define ESC_IF_H

#include <stdbool.h>
#include <stdint.h>

bool     esc_hw_init(void);                             /* SPI+复位+自检(读 ESC Type) */
bool     esc_hw_ready(void);                            /* 自检通过标志 */
void     esc_hw_irq_init(void);                         /* EXTI1 中断配置 */
void     esc_hw_reset(void);                            /* RST_N 复位脉冲 */
uint8_t  esc_read8(uint16_t addr);
uint16_t esc_read16(uint16_t addr);
uint32_t esc_read32(uint16_t addr);
void     esc_write16(uint16_t addr, uint16_t val);
void     esc_write32(uint16_t addr, uint32_t val);
void     esc_read_block(uint16_t addr, uint8_t *buf, uint16_t len);   /* 地址自增 */
void     esc_write_block(uint16_t addr, const uint8_t *buf, uint16_t len);

#endif /* ESC_IF_H */
