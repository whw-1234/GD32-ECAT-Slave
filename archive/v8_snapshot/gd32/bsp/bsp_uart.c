/**
 * ============================================================================
 *  bsp_uart.c — 日志串口驱动（GD32 USART1 @ PD5/PD6，经 RS485 自动换向输出）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. GD32 SPL 配置顺序: usart_deinit -> 波特率 -> 字长/停止/校验 ->
 *      收发使能 -> usart_enable。
 *   2. 阻塞发送: 等 TBE(发送寄存器空)再写下一个字节，日志量小可接受。
 * ============================================================================
 */
#include "bsp_uart.h"
#include "board.h"

void bsp_uart_init(void)
{
    LOG_GPIO_CLK_EN();
    LOG_USART_CLK_EN();

    gpio_mode_set(LOG_TX_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, LOG_TX_PIN);
    gpio_mode_set(LOG_RX_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, LOG_RX_PIN);
    gpio_output_options_set(LOG_TX_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, LOG_TX_PIN);
    gpio_af_set(LOG_TX_PORT, LOG_GPIO_AF, LOG_TX_PIN);
    gpio_af_set(LOG_RX_PORT, LOG_GPIO_AF, LOG_RX_PIN);

    usart_deinit(LOG_USART);
    usart_baudrate_set(LOG_USART, LOG_BAUD);
    usart_word_length_set(LOG_USART, USART_WL_8BIT);
    usart_stop_bit_set(LOG_USART, USART_STB_1BIT);
    usart_parity_config(LOG_USART, USART_PM_NONE);
    usart_transmit_config(LOG_USART, USART_TRANSMIT_ENABLE);
    usart_receive_config(LOG_USART, USART_RECEIVE_ENABLE);
    usart_enable(LOG_USART);
}

void bsp_uart_write(const uint8_t *data, uint16_t len)
{
    if (data == NULL || len == 0u) {
        return;
    }
    for (uint16_t i = 0u; i < len; i++) {
        while (usart_flag_get(LOG_USART, USART_FLAG_TBE) == RESET) {
            /* 等发送寄存器空 */
        }
        usart_data_transmit(LOG_USART, data[i]);
    }
    while (usart_flag_get(LOG_USART, USART_FLAG_TC) == RESET) {
        /* 最后一字节等移位完成 */
    }
}

uint32_t bsp_uart_tx_baud(void)
{
    return LOG_BAUD;
}
