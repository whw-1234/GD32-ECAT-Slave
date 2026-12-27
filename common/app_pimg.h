/**
 * ============================================================================
 *  app_pimg.h — 过程映像：主站↔从站周期交换的唯一数据定义
 * ----------------------------------------------------------------------------
 *  布局（4 字节出 + 4 字节进，位定义用掩码不用位域——跨机器可移植）:
 *
 *  输出 RxPDO（主站->从站）:
 *    B0  bit0 BUZZER_REQ   上升沿请求一次 BUZZ_ONCE
 *        bit1..7 预留(必须为0)
 *    B1..B3 预留(必须为0)
 *
 *  输入 TxPDO（从站->主站）:
 *    B0  bit0 KEY1  bit1 KEY2  bit2..7 预留(读0)
 *    B1  应用状态(app_state_t: 0=INIT 1=RUN 2=FAULT)
 *    B2  心跳(每周期+1，主站用于判断应用活着)
 *    B3  激活错误位掩码(app_error.h err_code_t 位图)
 *
 *  本文件 + ESI 文件 + 主站变量三处必须一致；改这里必须同步改 ESI。
 * ============================================================================
 */
#ifndef APP_PIMG_H
#define APP_PIMG_H

#include <stdbool.h>
#include <stdint.h>

#define PIMG_OUT_SIZE   4u
#define PIMG_IN_SIZE    4u

#define OUT_BIT_BUZZER_REQ   0x01u

#define IN_BIT_KEY1          0x01u
#define IN_BIT_KEY2          0x02u

void pimg_apply_outputs(const uint8_t out[PIMG_OUT_SIZE]);  /* 输出->本地动作 */
void pimg_collect_inputs(uint8_t in[PIMG_IN_SIZE]);         /* 本地状态->输入 */
void pimg_heartbeat_tick(void);                             /* 每周期调用 */

#endif /* APP_PIMG_H */
