/**
 * ============================================================================
 *  bsp_gpio.c — 板载 GPIO 初始化实现（GD32 SPL）
 * ----------------------------------------------------------------------------
 *  要点: GD32 SPL 两步配置: gpio_mode_set(方向/上下拉) +
 *        gpio_output_options_set(输出类型/速度)——与 STM32 单函数不同。
 * ============================================================================
 */
#include "bsp_gpio.h"
#include "board.h"

void bsp_gpio_init(void)
{
    KEY_GPIO_CLK_EN();
    gpio_mode_set(KEY1_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, KEY1_PIN);
    gpio_mode_set(KEY2_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, KEY2_PIN);

    BUZZ_GPIO_CLK_EN();
    gpio_mode_set(BUZZ_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BUZZ_PIN);
    gpio_output_options_set(BUZZ_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, BUZZ_PIN);
    gpio_bit_reset(BUZZ_PORT, BUZZ_PIN);
}
