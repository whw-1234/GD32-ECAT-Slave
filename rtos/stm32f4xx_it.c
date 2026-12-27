/**
 * ============================================================================
 *  stm32f4xx_it.c — RTOS 版中断服务程序
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. SVC/PendSV/SysTick 三个系统异常交给 FreeRTOS 移植层——这是 RTOS 移植
 *      的标志性改动；HAL 时基已迁 TIM7（见 hal_timebase.c，IRQ 也在那里）。
 *   2. NMI 仍接 CSS。V5 追加 EXTI1(ESC IRQ)，V6 追加 EXTI3(SYNC0)。
 * ============================================================================
 */
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "board.h"
#include "ecat_slv.h"
#include "app_ecat.h"

/* RVDS 移植层的 portmacro.h 未给这三个内核入口原型，显式声明消除隐式告警 */
extern void vPortSVCHandler(void);
extern void xPortPendSVHandler(void);
extern void xPortSysTickHandler(void);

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

void SVC_Handler(void)           { vPortSVCHandler(); }
void PendSV_Handler(void)        { xPortPendSVHandler(); }
void SysTick_Handler(void)       { xPortSysTickHandler(); }

/* ESC IRQ: 读清 AL 事件并处理状态迁移；通知 TaskECat 立即交换周期数据 */
void EXTI1_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(ESC_IRQ_PIN) != RESET)
    {
        __HAL_GPIO_EXTI_CLEAR_IT(ESC_IRQ_PIN);
        ecat_slv_service();
        app_ecat_kick_from_isr();
    }
}

/* ESC SYNC0(PD3): DC 同步事件 -> TaskECat 周期对齐 */
void EXTI3_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(ESC_SYNC0_PIN) != RESET)
    {
        __HAL_GPIO_EXTI_CLEAR_IT(ESC_SYNC0_PIN);
        app_ecat_kick_from_isr();
    }
}
