/**
 * ============================================================================
 *  board.h — 板级引脚映射与硬件常量（GD32 原生版 / GD32 SPL 命名）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 全部引脚集中在此定义，禁止其他文件出现裸引脚号/裸端口。
 *   2. GD32 与 STM32 的外设序号整体偏移 1（GD32 = STM32 序号 - 1）：
 *      本板 PD5/PD6 在 GD32 是 USART1（STM32 叫 USART2），
 *      PA5~PA7 在 GD32 是 SPI0（STM32 叫 SPI1），PB10/PB11 是 I2C1。
 *      ——这是 GD32 移植最容易踩的坑（ADR D16 差异清单）。
 *   3. 硬件固定的引脚（SWD PA13/14、晶振 PH0/1）不在此定义。
 * ============================================================================
 */
#ifndef BOARD_H
#define BOARD_H

#include "gd32f4xx.h"

/* 初始化失败统一入口（实现在 main.c）：致命错误不可恢复，停在这里 */
void Error_Handler(void);

/* ------------------------------ 日志串口 ------------------------------
 * 网络名 UART_TX/UART_RX (PD5/PD6) -> SP3485 -> 485 端子
 * GD32: PD5/PD6 复用 AF7 = USART1
 */
#define LOG_USART            USART1
#define LOG_USART_CLK_EN()   rcu_periph_clock_enable(RCU_USART1)
#define LOG_GPIO_CLK_EN()    rcu_periph_clock_enable(RCU_GPIOD)
#define LOG_TX_PORT          GPIOD
#define LOG_TX_PIN           GPIO_PIN_5          /* UART_TX */
#define LOG_RX_PORT          GPIOD
#define LOG_RX_PIN           GPIO_PIN_6          /* UART_RX */
#define LOG_GPIO_AF          GPIO_AF_7
#define LOG_BAUD             115200u

/* ------------------------------ 用户按键 ------------------------------
 * 网络名 BUTTON1/2 (PC2/PC3)，板载 4.7K 上拉 + 100nF，按下接地
 */
#define KEY_GPIO_CLK_EN()    rcu_periph_clock_enable(RCU_GPIOC)
#define KEY_NUM              2u
#define KEY1_PORT            GPIOC
#define KEY1_PIN             GPIO_PIN_2          /* BUTTON1 */
#define KEY2_PORT            GPIOC
#define KEY2_PIN             GPIO_PIN_3          /* BUTTON2 */

/* ------------------------------ 蜂鸣器 ------------------------------
 * 网络名 FMQ (PA9) -> SS8050 三极管驱动，高电平响，1N5819 续流
 */
#define BUZZ_GPIO_CLK_EN()   rcu_periph_clock_enable(RCU_GPIOA)
#define BUZZ_PORT            GPIOA
#define BUZZ_PIN             GPIO_PIN_9          /* FMQ */

/* --------------------- EtherCAT ESC (LAN9252) 引脚 --------------------- */
#define ESC_GPIO_CLK_EN()    do { rcu_periph_clock_enable(RCU_GPIOA); \
                                  rcu_periph_clock_enable(RCU_GPIOD); } while (0)
#define ESC_SPI              SPI0                /* GD32: PA5~PA7 = SPI0 */
#define ESC_SPI_CLK_EN()     rcu_periph_clock_enable(RCU_SPI0)
#define ESC_SCK_PORT         GPIOA
#define ESC_SCK_PIN          GPIO_PIN_5          /* SPI_SCK  */
#define ESC_MISO_PORT        GPIOA
#define ESC_MISO_PIN         GPIO_PIN_6          /* SPI_MISO */
#define ESC_MOSI_PORT        GPIOA
#define ESC_MOSI_PIN         GPIO_PIN_7          /* SPI_MOSI */
#define ESC_CS_PORT          GPIOA
#define ESC_CS_PIN           GPIO_PIN_8          /* SPI_CS   */
#define ESC_SPI_AF           GPIO_AF_5

#define ESC_IRQ_PORT         GPIOA
#define ESC_IRQ_PIN          GPIO_PIN_1          /* IRQ  -> EXTI1 */
#define ESC_SYNC0_PORT       GPIOD
#define ESC_SYNC0_PIN        GPIO_PIN_3          /* SYNC0 -> EXTI3 */
#define ESC_SYNC1_PORT       GPIOD
#define ESC_SYNC1_PIN        GPIO_PIN_4          /* SYNC1 -> EXTI4 */
#define ESC_RST_PORT         GPIOD
#define ESC_RST_PIN          GPIO_PIN_9          /* RST_N, 低有效 */

/* ------------------------------ OLED ------------------------------
 * 网络名 SCL2/SDA2 (PB10/PB11) -> GD32: I2C1（STM32 叫 I2C2）
 */
#define OLED_I2C             I2C1
#define OLED_I2C_CLK_EN()    rcu_periph_clock_enable(RCU_I2C1)
#define OLED_GPIO_CLK_EN()   rcu_periph_clock_enable(RCU_GPIOB)
#define OLED_SCL_PORT        GPIOB
#define OLED_SCL_PIN         GPIO_PIN_10
#define OLED_SDA_PORT        GPIOB
#define OLED_SDA_PIN         GPIO_PIN_11
#define OLED_GPIO_AF         GPIO_AF_4

#endif /* BOARD_H */
