/**
 * ============================================================================
 *  bsp_gpio.c — 板载 GPIO 初始化实现
 * ----------------------------------------------------------------------------
 *  要点: 只做"一次性引脚配置"；读写动作在 bsp_port.c（port 接口层），
 *        引脚定义一律取自 board.h，此处不得出现裸引脚号。
 * ============================================================================
 */
#include "bsp_gpio.h"
#include "board.h"

void bsp_gpio_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    KEY_GPIO_CLK_EN();
    gpio.Pin  = KEY1_PIN | KEY2_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;                    /* 板载 4.7K 上拉，MCU 浮空 */
    HAL_GPIO_Init(KEY1_PORT, &gpio);

    BUZZ_GPIO_CLK_EN();
    gpio.Pin   = BUZZ_PIN;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZ_PORT, &gpio);
    HAL_GPIO_WritePin(BUZZ_PORT, BUZZ_PIN, GPIO_PIN_RESET);
}
