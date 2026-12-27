/**
 * ============================================================================
 *  app_error.c — 错误码管理实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 错误的"行为"全部在 s_desc[]：严重级决定是否驱动状态机，need_ack
 *      决定恢复是否要人工确认——新增错误 = 加枚举 + 加表行。
 *   2. 位图 s_active 管理激活集合；raise 幂等，重复上报只打 DEBUG。
 *   3. 对外只做"事实记录 + 通知"，不做恢复策略决策——策略集中在
 *      clear_all() 的确认语义里。
 * ============================================================================
 */
#include <string.h>
#include "app_error.h"
#include "app_state.h"
#include "app_log.h"
#include "app_buzzer.h"

typedef struct
{
    const char *name;
    uint8_t     sev;        /* err_sev_t */
    bool        need_ack;   /* 恢复是否需要人工确认 */
} err_desc_t;

static const err_desc_t s_desc[ERR_NUM] = {
    { "NONE",           ERR_SEV_INFO,  false },  /* ERR_NONE 占位 */
    { "PARAM_CORRUPT",  ERR_SEV_WARN,  false },  /* 默认值兜底可继续跑 */
    { "SELFTEST_FAIL",  ERR_SEV_FAULT, true  },
    { "DEMO_FAULT",     ERR_SEV_FAULT, true  },
};

static uint8_t s_active;                /* 位图: bit n = ERR n 激活 */
static void (*s_bb_hook)(uint32_t, uint8_t);    /* 黑匣子钩子(V7, main 注册) */

void error_init(void)
{
    s_active = 0u;
}

void error_set_blackbox_hook(void (*fn)(uint32_t, uint8_t))
{
    s_bb_hook = fn;
}

void error_raise(err_code_t code)
{
    if (code <= ERR_NONE || code >= ERR_NUM)
    {
        return;
    }
    uint8_t bit = (uint8_t)(1u << code);
    if (s_active & bit)
    {
        LOG_D("err", "raise again: %s", s_desc[code].name);
        return;
    }
    s_active |= bit;
    LOG_E("err", "raise: %s (sev %u)", s_desc[code].name, s_desc[code].sev);

    if (s_desc[code].sev == ERR_SEV_FAULT)
    {
        app_state_dispatch(APP_EV_FAULT_SET);
        if (s_bb_hook != NULL)
        {
            s_bb_hook((uint32_t)code, 0u);      /* al_state 由主循环更新 */
        }
    }
}

void error_clear(err_code_t code)
{
    if (code <= ERR_NONE || code >= ERR_NUM)
    {
        return;
    }
    s_active &= (uint8_t)~(1u << code);
    LOG_I("err", "clear: %s", s_desc[code].name);
}

void error_clear_all(void)
{
    /* 清除≠修复：故障源若仍在，业务代码会立刻重新 raise——这是预期的
     * 自愈语义；这里只负责"确认+清位图+尝试恢复状态机"。 */
    bool had_fault = (error_first_fault() != ERR_NONE);

    for (uint32_t c = 1u; c < ERR_NUM; c++)
    {
        error_clear((err_code_t)c);
    }

    if (had_fault)
    {
        app_state_dispatch(APP_EV_FAULT_CLEAR);
        app_buzzer_play(BUZZ_ONCE);
    }
}

bool error_active(err_code_t code)
{
    return (code < ERR_NUM) && ((s_active & (uint8_t)(1u << code)) != 0u);
}

uint8_t error_active_mask(void)
{
    return s_active;
}

err_code_t error_first_fault(void)
{
    for (uint32_t c = 1u; c < ERR_NUM; c++)
    {
        if ((s_active & (uint8_t)(1u << c)) != 0u &&
            s_desc[c].sev == ERR_SEV_FAULT) {
            return (err_code_t)c;
        }
    }
    return ERR_NONE;
}
