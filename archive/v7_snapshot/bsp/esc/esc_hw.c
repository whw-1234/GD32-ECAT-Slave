/**
 * ============================================================================
 *  esc_hw.c — LAN9252 SPI PDI 硬件驱动
 * ----------------------------------------------------------------------------
 *  协议（LAN9252 DS, SPI Slave PDI 节）:
 *    读 : CS拉低 -> 0x03 -> 16位地址(MSB先) -> 连续读数据
 *    写 : CS拉低 -> 0x02 -> 16位地址(MSB先) -> 连续写数据
 *    地址自动递增；读写均以 CS 拉高结束。
 *  要点:
 *   1. SPI1 @ APB2 84MHz / 8 = 10.5MHz 起步（手册上限内偏保守），MSB 先行。
 *   2. 自检: 读 ESC Type 寄存器（期望值见 esc_regs.h 标注 [B]，bring-up 核对）。
 *   3. IRQ(PA1)/RST_N(PD9) 的引脚级操作在本文件，事件派发在协议栈。
 * ============================================================================
 */
#include "esc_if.h"
#include "esc_regs.h"
#include "board.h"
#include "app_log.h"
#include "stm32f4xx_hal.h"

/* bring-up 实测核对用（esc_regs.h 标注 [B]） */
#define ESC_TYPE_EXPECTED      0x8813u
#define ESC_VENDOR_EXPECTED    0x0000064Bu

static SPI_HandleTypeDef s_hesc;
static bool s_esc_ok;

/* ---------------- 底层 SPI 事务 ---------------- */
static void cs_low(void)  { HAL_GPIO_WritePin(ESC_CS_PORT, ESC_CS_PIN, GPIO_PIN_RESET); }
static void cs_high(void) { HAL_GPIO_WritePin(ESC_CS_PORT, ESC_CS_PIN, GPIO_PIN_SET); }

static uint8_t spi_xfer(uint8_t b)
{
    uint8_t r = 0;
    (void)HAL_SPI_TransmitReceive(&s_hesc, &b, &r, 1u, 10u);
    return r;
}

/* ---------------- esc_if 接口实现 ---------------- */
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
    if (len == 0u)
    {
        return;
    }
    cs_low();
    esc_cmd_addr(0x03u, addr);
    for (uint16_t i = 0; i < len; i++)
    {
        buf[i] = spi_xfer(0u);
    }
    cs_high();
}

void esc_write_block(uint16_t addr, const uint8_t *buf, uint16_t len)
{
    if (len == 0u)
    {
        return;
    }
    cs_low();
    esc_cmd_addr(0x02u, addr);
    for (uint16_t i = 0; i < len; i++)
    {
        (void)spi_xfer(buf[i]);
    }
    cs_high();
}

/* ---------------- 初始化 ---------------- */
void esc_hw_reset(void)
{
    /* RST_N 低脉冲 >= 1ms 后拉高（LAN9252 DS 复位时序） */
    HAL_GPIO_WritePin(ESC_RST_PORT, ESC_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(2u);
    HAL_GPIO_WritePin(ESC_RST_PORT, ESC_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(20u);                             /* 内部启动 */
}

static void esc_hw_pins_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    ESC_GPIO_CLK_EN();
    ESC_SPI_CLK_EN();

    gpio.Pin       = ESC_SCK_PIN | ESC_MISO_PIN | ESC_MOSI_PIN;
    gpio.Mode      = GPIO_MODE_AF_PP;
    gpio.Pull      = GPIO_NOPULL;
    gpio.Speed     = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = ESC_SPI_AF;
    HAL_GPIO_Init(ESC_SCK_PORT, &gpio);

    gpio.Pin       = ESC_CS_PIN;
    gpio.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio.Pull      = GPIO_PULLUP;
    HAL_GPIO_Init(ESC_CS_PORT, &gpio);
    cs_high();

    gpio.Pin       = ESC_IRQ_PIN | ESC_SYNC0_PIN;
    gpio.Mode      = GPIO_MODE_INPUT;
    gpio.Pull      = GPIO_NOPULL;
    HAL_GPIO_Init(ESC_IRQ_PORT, &gpio);

    gpio.Pin       = ESC_RST_PIN;
    gpio.Mode      = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(ESC_RST_PORT, &gpio);
}

static void esc_hw_irq_pin_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin  = ESC_IRQ_PIN | ESC_SYNC0_PIN;
    gpio.Mode = GPIO_MODE_IT_FALLING;               /* IRQ/SYNC0 边沿 [B] */
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ESC_IRQ_PORT, &gpio);
    HAL_GPIO_Init(ESC_SYNC0_PORT, &gpio);
}

void esc_hw_irq_init(void)
{
    /* ESC IRQ(PA1)->EXTI1, SYNC0(PD3)->EXTI3；NVIC 优先级 5（FromISR 纪律） */
    esc_hw_irq_pin_init();
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    HAL_NVIC_SetPriority(EXTI1_IRQn, 5u, 0u);
    HAL_NVIC_EnableIRQ(EXTI1_IRQn);
    HAL_NVIC_SetPriority(EXTI3_IRQn, 5u, 0u);
    HAL_NVIC_EnableIRQ(EXTI3_IRQn);
}

bool esc_hw_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    uint16_t type;
    uint32_t vid;

    esc_hw_pins_init();
    esc_hw_reset();

    s_hesc.Instance               = ESC_SPI;
    s_hesc.Init.Mode              = SPI_MODE_MASTER;
    s_hesc.Init.Direction         = SPI_DIRECTION_2LINES;
    s_hesc.Init.DataSize          = SPI_DATASIZE_8BIT;
    s_hesc.Init.CLKPolarity       = SPI_POLARITY_LOW;    /* CPOL=0 */
    s_hesc.Init.CLKPhase          = SPI_PHASE_1EDGE;     /* CPHA=0 */
    s_hesc.Init.NSS               = SPI_NSS_SOFT;
    s_hesc.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;   /* 84/8 = 10.5MHz */
    s_hesc.Init.FirstBit          = SPI_FIRSTBIT_MSB;
    if (HAL_SPI_Init(&s_hesc) != HAL_OK)
    {
        Error_Handler();
    }

    /* 自检: ESC Type + Vendor ID（期望值 [B]，不符只告警不停车——bring-up 对照） */
    type = esc_read16(ESC_REG_TYPE);
    vid  = esc_read32(ESC_REG_VENDOR_ID);
    if (type != ESC_TYPE_EXPECTED || vid != ESC_VENDOR_EXPECTED)
    {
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

    (void)gpio;
    return s_esc_ok;
}

bool esc_hw_ready(void)
{
    return s_esc_ok;
}
