/**
 * ============================================================================
 *  board.h — 板级引脚映射与硬件常量（全项目唯一来源）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 所有引脚集中在此定义，禁止其他文件出现裸引脚号/裸端口；
 *      换板、改版只改这一个文件。
 *   2. 注释里的网络名与原理图 SCH_Schematic1_2026-11-08.pdf 一一对应，
 *      读代码 = 读原理图。
 *   3. 硬件固定的引脚（SWD PA13/14、晶振 PH0/1、USB PA11/12）不在此定义，
 *      由 CubeMX 生成的工程默认配置处理。
 * ============================================================================
 */
#ifndef BOARD_H
#define BOARD_H

#include "stm32f4xx_hal.h"

/* 初始化失败统一入口（实现在 main.c）：致命错误不可恢复，停在这里 */
void Error_Handler(void);

/* ------------------------------ 日志串口 ------------------------------
 * 网络名 UART_TX/UART_RX (PD5/PD6) -> SP3485 -> 485 端子
 * 板载三极管自动换向，MCU 当普通 UART 用即可
 */
#define LOG_USART            USART2
#define LOG_USART_CLK_EN()   __HAL_RCC_USART2_CLK_ENABLE()
#define LOG_GPIO_CLK_EN()    __HAL_RCC_GPIOD_CLK_ENABLE()
#define LOG_TX_PORT          GPIOD
#define LOG_TX_PIN           GPIO_PIN_5          /* UART_TX */
#define LOG_RX_PORT          GPIOD
#define LOG_RX_PIN           GPIO_PIN_6          /* UART_RX */
#define LOG_GPIO_AF          GPIO_AF7_USART2
#define LOG_BAUD             115200u

/* ------------------------------ 用户按键 ------------------------------
 * 网络名 BUTTON1/2 (PC2/PC3)，板载 4.7K 上拉 + 100nF，按下接地
 * BUTTON3/4 (PC4/PC5) 原理图只有网络无按键，预留
 */
#define KEY_GPIO_CLK_EN()    __HAL_RCC_GPIOC_CLK_ENABLE()
#define KEY_NUM              2u
#define KEY1_PORT            GPIOC
#define KEY1_PIN             GPIO_PIN_2          /* BUTTON1 */
#define KEY2_PORT            GPIOC
#define KEY2_PIN             GPIO_PIN_3          /* BUTTON2 */

/* ------------------------------ 蜂鸣器 ------------------------------
 * 网络名 FMQ (PA9) -> SS8050 三极管驱动，高电平响，1N5819 续流
 */
#define BUZZ_GPIO_CLK_EN()   __HAL_RCC_GPIOA_CLK_ENABLE()
#define BUZZ_PORT            GPIOA
#define BUZZ_PIN             GPIO_PIN_9          /* FMQ */

/* --------------------- EtherCAT ESC (LAN9252) 引脚登记 ---------------------
 * S1 只登记不使用；S3 的 esc_hw 驱动从这里取引脚
 */
#define ESC_GPIO_CLK_EN()    do { __HAL_RCC_GPIOA_CLK_ENABLE(); \
                                  __HAL_RCC_GPIOD_CLK_ENABLE(); } while (0)
#define ESC_SPI              SPI1
#define ESC_SPI_CLK_EN()     __HAL_RCC_SPI1_CLK_ENABLE()
#define ESC_SCK_PORT         GPIOA
#define ESC_SCK_PIN          GPIO_PIN_5          /* SPI_SCK  */
#define ESC_MISO_PORT        GPIOA
#define ESC_MISO_PIN         GPIO_PIN_6          /* SPI_MISO */
#define ESC_MOSI_PORT        GPIOA
#define ESC_MOSI_PIN         GPIO_PIN_7          /* SPI_MOSI */
#define ESC_CS_PORT          GPIOA
#define ESC_CS_PIN           GPIO_PIN_8          /* SPI_CS   */
#define ESC_SPI_AF           GPIO_AF5_SPI1

#define ESC_IRQ_PORT         GPIOA
#define ESC_IRQ_PIN          GPIO_PIN_1          /* IRQ  -> EXTI1 */
#define ESC_SYNC0_PORT       GPIOD
#define ESC_SYNC0_PIN        GPIO_PIN_3          /* SYNC0 -> EXTI3 */
#define ESC_SYNC1_PORT       GPIOD
#define ESC_SYNC1_PIN        GPIO_PIN_4          /* SYNC1 -> EXTI4 */
#define ESC_RST_PORT         GPIOD
#define ESC_RST_PIN          GPIO_PIN_9          /* RST_N, 低有效 */

#endif /* BOARD_H */
