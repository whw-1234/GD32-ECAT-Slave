/**
 * ============================================================================
 *  stm32f4xx_it.c — 裸机版中断服务程序
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. NMI -> HAL_RCC_NMI_IRQHandler：CSS(晶振失效)走 NMI，回调到 bsp_clock。
 *   2. SysTick -> HAL_IncTick：HAL 全部超时的心跳。
 *   3. V5 将追加 EXTI1(ESC IRQ)；V6 追加 EXTI3(SYNC0)。
 * ============================================================================
 */
#include "stm32f4xx_hal.h"
#include "board.h"
#include "app_ecat.h"
#include "ecat_slv.h"
#include "app_sched.h"

void NMI_Handler(void)
{
    HAL_RCC_NMI_IRQHandler();
}

void HardFault_Handler(void)
{
    while (1)
    {
    }
}
void MemManage_Handler(void)
{
    while (1)
    {
    }
}
void BusFault_Handler(void)
{
    while (1)
    {
    }
}
void UsageFault_Handler(void)
{
    while (1)
    {
    }
}
void SVC_Handler(void)
{
}
void DebugMon_Handler(void)
{
}
void PendSV_Handler(void)
{
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}

/* ESC IRQ: 读清 AL 事件并处理状态迁移；周期数据交换仍由 5ms 轮询(V6 切 SYNC0) */
void EXTI1_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(ESC_IRQ_PIN) != RESET)
    {
        __HAL_GPIO_EXTI_CLEAR_IT(ESC_IRQ_PIN);
        ecat_slv_service();
        app_sched_kick_irq();
    }
}

/* ESC SYNC0(PD3): DC 同步事件 -> 周期交换对齐 SYNC0（V6） */
void EXTI3_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(ESC_SYNC0_PIN) != RESET)
    {
        __HAL_GPIO_EXTI_CLEAR_IT(ESC_SYNC0_PIN);
        app_sched_kick_irq();
    }
}
