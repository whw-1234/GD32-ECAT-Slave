/**
 * ============================================================================
 *  gd32f4xx_it.c — GD32 裸机版中断服务程序
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. SysTick 递增系统毫秒时基（GD32 无 ST 式 CSS->NMI，时钟监视差异见 ADR D16）。
 *   2. EXTI1 = ESC IRQ（读清 AL 事件+状态迁移），EXTI3 = SYNC0（DC 对齐）。
 * ============================================================================
 */
#include "gd32f4xx_it.h"
#include "gd32f4xx_exti.h"
#include "board.h"
#include "bsp_sys.h"
#include "ecat_slv.h"
#include "app_sched.h"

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
}

void DebugMon_Handler(void)
{
}

void PendSV_Handler(void)
{
}

void SysTick_Handler(void)
{
    sys_tick_inc();
}

/* ESC IRQ: 读清 AL 事件并处理状态迁移；周期数据交换仍由 5ms 轮询(V6 切 SYNC0) */
void EXTI1_IRQHandler(void)
{
    if (exti_interrupt_flag_get((exti_line_enum)ESC_IRQ_PIN) != RESET) {
        exti_interrupt_flag_clear((exti_line_enum)ESC_IRQ_PIN);
        ecat_slv_service();
        app_sched_kick_irq();
    }
}

/* ESC SYNC0(PD3): DC 同步事件 -> 周期交换对齐 SYNC0 */
void EXTI3_IRQHandler(void)
{
    if (exti_interrupt_flag_get((exti_line_enum)ESC_SYNC0_PIN) != RESET) {
        exti_interrupt_flag_clear((exti_line_enum)ESC_SYNC0_PIN);
        app_sched_kick_irq();
    }
}
