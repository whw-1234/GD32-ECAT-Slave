/**
 * ============================================================================
 *  app_pimg.c — 过程映像实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. apply_outputs 只在"合法输入"上工作：预留位非零视为非法帧整体丢弃——
 *      向前兼容（将来加通道不炸老主站），也是坏帧防御。
 *   2. 蜂鸣请求用上升沿语义：主站置 1 -> 响一声自动清；主站保持 1 不会连续响。
 *   3. collect_inputs 每周期全量重打包——输入永远是当前快照，无增量残留。
 * ============================================================================
 */
#include <string.h>
#include "app_pimg.h"
#include "app_port.h"
#include "app_key.h"
#include "app_buzzer.h"
#include "app_error.h"
#include "app_log.h"
#include "app_state.h"

static bool     s_buzz_req_prev;        /* 上升沿检测 */
static uint8_t  s_heartbeat;

void pimg_heartbeat_tick(void)
{
    s_heartbeat++;                      /* uint8 自然回绕，主站只看变化 */
}

void pimg_apply_outputs(const uint8_t out[PIMG_OUT_SIZE])
{
    /* 非法帧防御: 预留位必须为 0 */
    if ((out[0] & ~OUT_BIT_BUZZER_REQ) != 0u ||
        out[1] != 0u || out[2] != 0u || out[3] != 0u) {
        LOG_W("pimg", "reserved bits set, frame dropped");
        return;
    }

    bool req = (out[0] & OUT_BIT_BUZZER_REQ) != 0u;
    if (req && !s_buzz_req_prev)
    {
        app_buzzer_play(BUZZ_ONCE);
    }
    s_buzz_req_prev = req;
}

void pimg_collect_inputs(uint8_t in[PIMG_IN_SIZE])
{
    uint8_t keys, st, mask;

    /* 三字段分属不同模块（key/state/error），用极短临界区取同拍快照 */
    port_crit_enter();
    keys = (uint8_t)((app_key_pressed_raw(KEY_ID_1) ? IN_BIT_KEY1 : 0u) |
                     (app_key_pressed_raw(KEY_ID_2) ? IN_BIT_KEY2 : 0u));
    st   = (uint8_t)app_state_get();
    mask = error_active_mask();
    port_crit_exit();

    memset(in, 0, PIMG_IN_SIZE);
    in[0] = keys;
    in[1] = st;
    in[2] = s_heartbeat;
    in[3] = mask;
}
