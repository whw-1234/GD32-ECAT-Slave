/**
 * ============================================================================
 *  stm32f4xx_it.c — 中断服务程序
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. NMI_Handler 必须调 HAL_RCC_NMI_IRQHandler——CSS(晶振失效)走 NMI 通道，
 *      最终回调到 bsp_clock.c 的 HAL_RCC_CSSCallback()。漏了这条 CSS 是哑的。
 *   2. SysTick_Handler 调 HAL_IncTick()——HAL_GetTick()/全部超时的心脏。
 *   3. S3 将在这里追加 EXTI1(ESC IRQ)/EXTI3(SYNC0) 服务程序。
 * ============================================================================
 */
#include "stm32f4xx_it.h"
#include "stm32f4xx_hal.h"

void NMI_Handler(void)
{
    HAL_RCC_NMI_IRQHandler();
}

void HardFault_Handler(void)     { while (1) { } }
void MemManage_Handler(void)     { while (1) { } }
void BusFault_Handler(void)      { while (1) { } }
void UsageFault_Handler(void)    { while (1) { } }
void SVC_Handler(void)           { }
void DebugMon_Handler(void)      { }
void PendSV_Handler(void)        { }

void SysTick_Handler(void)
{
    HAL_IncTick();
}
