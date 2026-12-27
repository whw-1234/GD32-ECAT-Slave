/**
 * ============================================================================
 *  bsp_clock.c — 系统时钟：HSE 25MHz -> PLL -> SYSCLK 168MHz
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 分频链: 25M /M(25)=1M, xN(336)=336M, /P(2)=168M(SYSCLK), /Q(7)=48M(USB).
 *      APB1=/4=42M(定时器x2=84M), APB2=/2=84M(定时器x2=168M)——均为手册上限。
 *   2. Flash 等待周期: 168MHz@3.3V 需 5WS，HAL_RCC_ClockConfig 的最后一个参数。
 *   3. 开 CSS: 外部晶振失效 -> NMI -> 自动回落 HSI 并标记故障，工业设备标配。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "board.h"

static volatile bool s_css_failed = false;

/* CSS 回调: 晶振失效时 HAL 从 NMI 调到这里（stm32f4xx_it.c 已接线） */
void HAL_RCC_CSSCallback(void)
{
    s_css_failed = true;
    /* S2 接入错误码管理器后改为上报 EC_CLK_LOST；当前先自愈在 HSI 上 */
}

bool bsp_clock_css_failed(void)
{
    return s_css_failed;
}

void bsp_clock_init(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    osc.OscillatorType      = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState            = RCC_HSE_ON;
    osc.PLL.PLLState        = RCC_PLL_ON;
    osc.PLL.PLLSource       = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLM            = 25;                     /* 25M -> 1M */
    osc.PLL.PLLN            = 336;                    /* 1M -> 336M */
    osc.PLL.PLLP            = RCC_PLLP_DIV2;          /* 336M/2 = 168M */
    osc.PLL.PLLQ            = 7;                      /* 336M/7 = 48M (USB) */
    if (HAL_RCC_OscConfig(&osc) != HAL_OK)
    {
        Error_Handler();
    }

    clk.ClockType       = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                          RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource    = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider   = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider  = RCC_HCLK_DIV4;
    clk.APB2CLKDivider  = RCC_HCLK_DIV2;
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_5) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_RCC_EnableCSS();
}
