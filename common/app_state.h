/**
 * ============================================================================
 *  app_state.h — 应用状态机（INIT/RUN/FAULT，迁移表驱动）
 * ----------------------------------------------------------------------------
 *  迁移图:
 *    INIT --SELFTEST_PASS--> RUN
 *    INIT --SELFTEST_FAIL--> FAULT
 *    RUN  --FAULT_SET------> FAULT
 *    FAULT --FAULT_CLEAR---> RUN
 *  其余任何"状态×事件"组合都是非法迁移 -> 记警告，状态不变。
 * ============================================================================
 */
#ifndef APP_STATE_H
#define APP_STATE_H

typedef enum
{
    APP_ST_INIT = 0,
    APP_ST_RUN,
    APP_ST_FAULT,
} app_state_t;

typedef enum
{
    APP_EV_SELFTEST_PASS = 0,
    APP_EV_SELFTEST_FAIL,
    APP_EV_FAULT_SET,
    APP_EV_FAULT_CLEAR,
} app_event_t;

app_state_t app_state_get(void);
const char *app_state_name(app_state_t st);
const char *app_event_name(app_event_t ev);
void        app_state_dispatch(app_event_t ev);

#endif /* APP_STATE_H */
