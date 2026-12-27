/**
 * ============================================================================
 *  app_error.h — 错误码管理：表驱动（名称/严重级/是否需确认）
 * ----------------------------------------------------------------------------
 *  语义:
 *   - raise 幂等：重复 raise 同一码不重复报警。
 *   - 严重级 FAULT -> 驱动应用状态机进 FAULT 态；恢复走 clear_all 确认。
 *   - 清除≠修复：故障源若仍在，业务会立刻重新 raise（自愈式语义）。
 *   - clear_all 只在"所有 FAULT 级错误已清除"时才让状态机回 RUN——
 *     确认语义，不是无脑清零。
 * ============================================================================
 */
#ifndef APP_ERROR_H
#define APP_ERROR_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    ERR_NONE = 0,
    ERR_PARAM_CORRUPT,      /* 参数区损坏，已用默认值 */
    ERR_SELFTEST_FAIL,      /* 自检失败 */
    ERR_DEMO_FAULT,         /* 演示故障（V1 长按语义保留） */
    ERR_NUM,
} err_code_t;

typedef enum
{
    ERR_SEV_INFO = 0,       /* 提示：只记录 */
    ERR_SEV_WARN,           /* 告警：记录+蜂鸣，不影响运行 */
    ERR_SEV_FAULT,          /* 故障：记录+进 FAULT 态，需确认恢复 */
} err_sev_t;

typedef void (*error_bb_fn_t)(uint32_t err_code, uint8_t al_state);
void       error_set_blackbox_hook(error_bb_fn_t fn);   /* V7: FAULT 级错误落黑匣子 */
void       error_init(void);
void       error_raise(err_code_t code);
void       error_clear(err_code_t code);
void       error_clear_all(void);          /* KEY2 长按语义 */
bool       error_active(err_code_t code);
uint8_t    error_active_mask(void);        /* 位掩码（V3 放进过程数据） */
err_code_t error_first_fault(void);        /* 第一个激活的 FAULT 级错误 */

#endif /* APP_ERROR_H */
