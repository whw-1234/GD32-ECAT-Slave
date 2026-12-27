/**
 * ============================================================================
 *  bsp_uart.h — 日志串口驱动（USART2，阻塞发送）
 * ============================================================================
 */
#ifndef BSP_UART_H
#define BSP_UART_H

#include <stdint.h>
#include "stm32f4xx_hal.h"

void     bsp_uart_init(void);
void     bsp_uart_write(const uint8_t *data, uint16_t len);  /* 阻塞发送 */
uint32_t bsp_uart_tx_baud(void);

#endif /* BSP_UART_H */
