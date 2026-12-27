/**
 * ============================================================================
 *  bsp_uart.c — 日志串口驱动（USART2 @ PD5/PD6，经板载 RS485 自动换向输出）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 配置四步: 开时钟 -> GPIO 复用(AF7) -> HAL_UART_Init -> (NVIC 可选)。
 *      这是所有外设初始化的通用套路，S3 的 SPI 也是这个模式。
 *   2. 阻塞发送: 日志量小(每行<100B@115200 约 9ms)，阻塞换简单，值得。
 *      若日志量变大，再升级 DMA+环形缓冲，接口不变。
 * ============================================================================
 */
#include "bsp_uart.h"
#include "board.h"

static UART_HandleTypeDef s_huart;

void bsp_uart_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    LOG_GPIO_CLK_EN();
    LOG_USART_CLK_EN();

    gpio.Pin       = LOG_TX_PIN | LOG_RX_PIN;
    gpio.Mode      = GPIO_MODE_AF_PP;
    gpio.Pull      = GPIO_PULLUP;
    gpio.Speed     = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = LOG_GPIO_AF;
    HAL_GPIO_Init(LOG_TX_PORT, &gpio);      /* TX/RX 同端口同AF，一次初始化 */

    s_huart.Instance          = LOG_USART;
    s_huart.Init.BaudRate     = LOG_BAUD;
    s_huart.Init.WordLength   = UART_WORDLENGTH_8B;
    s_huart.Init.StopBits     = UART_STOPBITS_1;
    s_huart.Init.Parity       = UART_PARITY_NONE;
    s_huart.Init.Mode         = UART_MODE_TX_RX;
    s_huart.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    s_huart.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&s_huart) != HAL_OK)
    {
        Error_Handler();
    }
}

void bsp_uart_write(const uint8_t *data, uint16_t len)
{
    if (data != NULL && len != 0u)
    {
        (void)HAL_UART_Transmit(&s_huart, (uint8_t *)data, len, 100u);
    }
}

uint32_t bsp_uart_tx_baud(void)
{
    return LOG_BAUD;
}
