/**
 * ============================================================================
 *  esc_hw.c — LAN9252 SPI PDI 硬件驱动（GD32 SPL: SPI0）
 * ----------------------------------------------------------------------------
 *  协议与 STM32 版完全一致（读 0x03 / 写 0x02 + 16 位地址 MSB 先）；
 *  寄存器访问换 GD32 SPL: spi_i2s_data_transmit/receive + TBE/RBNE 标志。
 *  自检: 读 ESC Type（期望值 [B]，bring-up 核对）。
 * ============================================================================
 */
#include "esc_if.h"
#include "esc_regs.h"
#include "board.h"
#include "app_log.h"
#include "gd32f4xx_spi.h"

#define ESC_TYPE_EXPECTED      0x8813u
#define ESC_VENDOR_EXPECTED    0x0000064Bu

static bool s_esc_ok;

static void cs_low(void)
{
    gpio_bit_reset(ESC_CS_PORT, ESC_CS_PIN);
}

static void cs_high(void)
{
    gpio_bit_set(ESC_CS_PORT, ESC_CS_PIN);
}

static uint8_t spi_xfer(uint8_t b)
{
    while (RESET == spi_i2s_flag_get(ESC_SPI, SPI_FLAG_TBE)) {
        /* 等发送空 */
    }
    spi_i2s_data_transmit(ESC_SPI, b);
    while (RESET == spi_i2s_flag_get(ESC_SPI, SPI_FLAG_RBNE)) {
        /* 等接收非空 */
    }
    return (uint8_t)spi_i2s_data_receive(ESC_SPI);
}

static void esc_cmd_addr(uint8_t cmd, uint16_t addr)
{
    (void)spi_xfer(cmd);
    (void)spi_xfer((uint8_t)(addr >> 8));
    (void)spi_xfer((uint8_t)(addr & 0xFFu));
}

uint8_t esc_read8(uint16_t addr)
{
    uint8_t v;
    cs_low();
    esc_cmd_addr(0x03u, addr);
    v = spi_xfer(0u);
    cs_high();
    return v;
}

uint16_t esc_read16(uint16_t addr)
{
    uint16_t v;
    cs_low();
    esc_cmd_addr(0x03u, addr);
    v  = (uint16_t)spi_xfer(0u) << 8;
    v |= spi_xfer(0u);
    cs_high();
    return v;
}

uint32_t esc_read32(uint16_t addr)
{
    uint32_t v;
    cs_low();
    esc_cmd_addr(0x03u, addr);
    v  = (uint32_t)spi_xfer(0u) << 24;
    v |= (uint32_t)spi_xfer(0u) << 16;
    v |= (uint32_t)spi_xfer(0u) << 8;
    v |= spi_xfer(0u);
    cs_high();
    return v;
}

void esc_write16(uint16_t addr, uint16_t val)
{
    cs_low();
    esc_cmd_addr(0x02u, addr);
    (void)spi_xfer((uint8_t)(val >> 8));
    (void)spi_xfer((uint8_t)(val & 0xFFu));
    cs_high();
}

void esc_write32(uint16_t addr, uint32_t val)
{
    cs_low();
    esc_cmd_addr(0x02u, addr);
    (void)spi_xfer((uint8_t)(val >> 24));
    (void)spi_xfer((uint8_t)(val >> 16));
    (void)spi_xfer((uint8_t)(val >> 8));
    (void)spi_xfer((uint8_t)(val & 0xFFu));
    cs_high();
}

void esc_read_block(uint16_t addr, uint8_t *buf, uint16_t len)
{
    if (len == 0u) {
        return;
    }
    cs_low();
    esc_cmd_addr(0x03u, addr);
    for (uint16_t i = 0; i < len; i++) {
        buf[i] = spi_xfer(0u);
    }
    cs_high();
}

void esc_write_block(uint16_t addr, const uint8_t *buf, uint16_t len)
{
    if (len == 0u) {
        return;
    }
    cs_low();
    esc_cmd_addr(0x02u, addr);
    for (uint16_t i = 0; i < len; i++) {
        (void)spi_xfer(buf[i]);
    }
    cs_high();
}

void esc_hw_reset(void)
{
    gpio_bit_reset(ESC_RST_PORT, ESC_RST_PIN);
    for (volatile uint32_t i = 0; i < 200000u; i++) {
        /* ~2ms 延时(168MHz 粗估)，不依赖 SysTick 时序 */
    }
    gpio_bit_set(ESC_RST_PORT, ESC_RST_PIN);
    for (volatile uint32_t i = 0; i < 2000000u; i++) {
        /* ~20ms 内部启动 */
    }
}

bool esc_hw_init(void)
{
    uint16_t type;
    uint32_t vid;

    /* 引脚: SPI0 AF5 + CS 推挽 + IRQ/SYNC0 输入 + RST 推挽 */
    ESC_GPIO_CLK_EN();
    ESC_SPI_CLK_EN();
    gpio_mode_set(ESC_SCK_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, ESC_SCK_PIN | ESC_MISO_PIN | ESC_MOSI_PIN);
    gpio_output_options_set(ESC_SCK_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, ESC_SCK_PIN | ESC_MOSI_PIN);
    gpio_af_set(ESC_SCK_PORT, ESC_SPI_AF, ESC_SCK_PIN | ESC_MISO_PIN | ESC_MOSI_PIN);
    gpio_mode_set(ESC_CS_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, ESC_CS_PIN);
    gpio_output_options_set(ESC_CS_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, ESC_CS_PIN);
    cs_high();
    gpio_mode_set(ESC_IRQ_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, ESC_IRQ_PIN);
    gpio_mode_set(ESC_SYNC0_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, ESC_SYNC0_PIN);
    gpio_mode_set(ESC_RST_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, ESC_RST_PIN);
    gpio_output_options_set(ESC_RST_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, ESC_RST_PIN);

    spi_parameter_struct cfg;
    spi_i2s_deinit(ESC_SPI);
    cfg.device_mode          = SPI_MASTER;
    cfg.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
    cfg.frame_size           = SPI_FRAMESIZE_8BIT;
    cfg.nss                  = SPI_NSS_SOFT;
    cfg.endian               = SPI_ENDIAN_MSB;
    cfg.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
    cfg.prescale             = SPI_PSC_8;           /* 84/8 = 10.5MHz */
    spi_init(ESC_SPI, &cfg);
    spi_enable(ESC_SPI);

    esc_hw_reset();

    type = esc_read16(ESC_REG_TYPE);
    vid  = esc_read32(ESC_REG_VENDOR_ID);
    if (type != ESC_TYPE_EXPECTED || vid != ESC_VENDOR_EXPECTED) {
        LOG_E("esc", "selfcheck FAIL: type=%04X vid=%08lX (expect %04X/%08lX)",
              type, (unsigned long)vid, ESC_TYPE_EXPECTED,
              (unsigned long)ESC_VENDOR_EXPECTED);
        s_esc_ok = false;
    }
    else
    {
        s_esc_ok = true;
        LOG_I("esc", "selfcheck OK: type=%04X vid=%08lX", type, (unsigned long)vid);
    }
    return s_esc_ok;
}

bool esc_hw_ready(void)
{
    return s_esc_ok;
}

void esc_hw_irq_init(void)
{
    /* ESC IRQ(PA1)->EXTI1, SYNC0(PD3)->EXTI3，下降沿；NVIC 优先级 5 */
    rcu_periph_clock_enable(RCU_SYSCFG);
    gpio_mode_set(ESC_IRQ_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, ESC_IRQ_PIN);
    gpio_mode_set(ESC_SYNC0_PORT, GPIO_MODE_INPUT, GPIO_PUPD_NONE, ESC_SYNC0_PIN);
    syscfg_exti_line_config(EXTI_SOURCE_GPIOA, EXTI_SOURCE_PIN1);
    syscfg_exti_line_config(EXTI_SOURCE_GPIOD, EXTI_SOURCE_PIN3);
    exti_init(EXTI_1, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
    exti_init(EXTI_3, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
    nvic_irq_enable(EXTI1_IRQn, 5u, 0u);
    nvic_irq_enable(EXTI3_IRQn, 5u, 0u);
}
