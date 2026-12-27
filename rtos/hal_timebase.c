/**
 * ============================================================================
 *  hal_timebase.c — HAL 时基迁 TIM7（RTOS 版专用）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. SysTick 已被 FreeRTOS 占用，HAL 的全部超时(HAL_Delay/UART timeout)
 *      改由 TIM7 提供 1ms tick——这是 RTOS+HAL 组合的标准做法，不做的
 *      后果是 HAL 超时全失效。
 *   2. HAL_InitTick 是 __weak，此处覆盖；TIM7 IRQ 优先级必须 >=5
 *      （数值上低于 configMAX_SYSCALL...），否则违反 FreeRTOS 中断纪律。
 * ============================================================================
 */
#include "stm32f4xx_hal.h"

static TIM_HandleTypeDef s_htim7;

HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    __HAL_RCC_TIM7_CLK_ENABLE();

    s_htim7.Instance               = TIM7;
    s_htim7.Init.Prescaler         = (uint32_t)((SystemCoreClock / 2u) / 1000u) - 1u; /* APB1 定时器 84MHz -> 1kHz */
    s_htim7.Init.Period            = 1000u - 1u;                                      /* 1ms */
    s_htim7.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    s_htim7.Init.CounterMode       = TIM_COUNTERMODE_UP;
    s_htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&s_htim7) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_NVIC_SetPriority(TIM7_IRQn, (uint8_t)TickPriority, 0u);
    HAL_NVIC_EnableIRQ(TIM7_IRQn);
    return HAL_TIM_Base_Start_IT(&s_htim7);
}

void TIM7_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&s_htim7);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM7)
    {
        HAL_IncTick();
    }
}
