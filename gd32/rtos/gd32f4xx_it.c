/**
 * ============================================================================
 *  gd32f4xx_it.c — GD32 RTOS 版中断服务程序
 * ----------------------------------------------------------------------------
 *  要点: SVC/PendSV/SysTick 交给 FreeRTOS 移植层；EXTI1=ESC IRQ，EXTI3=SYNC0。
 * ============================================================================
 */
#include "gd32f4xx_it.h"
#include "gd32f4xx_exti.h"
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
    while (1) {
        /* GD32 无 CSS->NMI 机制，此入口保留 */
    }
}

void HardFault_Handler(void)
{
    while (1) {
    }
}

void MemManage_Handler(void)
{
    while (1) {
    }
}

void BusFault_Handler(void)
{
    while (1) {
    }
}

void UsageFault_Handler(void)
{
    while (1) {
    }
}

void SVC_Handler(void)
{
    vPortSVCHandler();
}

void PendSV_Handler(void)
{
    xPortPendSVHandler();
}

void DebugMon_Handler(void)
{
}

void SysTick_Handler(void)
{
    xPortSysTickHandler();
}

/* ESC IRQ: 读清 AL 事件并处理状态迁移；通知 TaskECat 立即交换周期数据 */
void EXTI1_IRQHandler(void)
{
    if (exti_interrupt_flag_get((exti_line_enum)ESC_IRQ_PIN) != RESET) {
        exti_interrupt_flag_clear((exti_line_enum)ESC_IRQ_PIN);
        ecat_slv_service();
        app_ecat_kick_from_isr();
    }
}

/* ESC SYNC0(PD3): DC 同步事件 -> TaskECat 周期对齐 */
void EXTI3_IRQHandler(void)
{
    if (exti_interrupt_flag_get((exti_line_enum)ESC_SYNC0_PIN) != RESET) {
        exti_interrupt_flag_clear((exti_line_enum)ESC_SYNC0_PIN);
        app_ecat_kick_from_isr();
    }
}
