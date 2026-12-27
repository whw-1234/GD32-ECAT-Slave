/**
 * ============================================================================
 *  app_port.h — APP 层对硬件的"需求清单"（端口接口，全项目分层的关键）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. APP 层只 include 本文件，禁止出现任何芯片/驱动头文件——
 *      驱动层(BSP)按此清单实现真实版（bsp_port.c），未就位时由 port_stub.c 顶替。
 *   2. 接口粒度 = APP 关心的语义（按键是否按下），不是硬件细节（GPIO 读寄存器）。
 * ============================================================================
 */
#ifndef APP_PORT_H
#define APP_PORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* --- 时间：APP 内唯一时间来源（毫秒 tick，允许回绕） --- */
uint32_t port_time_ms(void);

/* --- 输入 --- */
bool port_key_pressed(uint8_t idx);        /* idx: 0..KEY_NUM-1，true=按下 */

/* --- 输出 --- */
void port_beep_set(bool on);               /* 蜂鸣器电平（高=响） */

/* --- 日志传输 --- */
void port_log_out(const char *data, uint16_t len);

/* --- 极短临界区（过程映像多字段同拍快照用，严禁在区内阻塞/调用复杂函数） ---
 * bare: PRIMASK 保存/关中断/恢复（单层，不嵌套）；rtos: taskENTER/EXIT_CRITICAL */
void port_crit_enter(void);
void port_crit_exit(void);

/* --- 参数区：驱动层提供两个等大小槽的读写（含擦除），策略在 APP 层 ---
 * V2 参数序列化: {版本u16, CRC16u16, 数据[]u16}，总长 PARAM_BLOB_SIZE
 */
#define PARAM_SLOT_NUM   2u
#define PARAM_SLOT_SIZE  256u
bool port_param_read_slot(uint8_t slot, uint8_t *buf, uint16_t len);
bool port_param_write_slot(uint8_t slot, const uint8_t *buf, uint16_t len);

/* --- EtherCAT 过程数据交换（S4 由 esc_hw 驱动实现，桩期替身） ---
 * APP 每个 EtherCAT 周期调用一次以下接口，方向:
 *   outputs = 主站写来的 RxPDO(从站读)；inputs = 从站上报的 TxPDO(从站写)
 */
typedef enum {
    /* 值 = EtherCAT AL Status 寄存器码（ETG.1000.4），非自编序号 */
    AL_UNKNOWN = 0x00,  /* ESC 不存在/未初始化/自检失败 */
    AL_INIT    = 0x01,
    AL_PREOP   = 0x02,
    AL_SAFEOP  = 0x04,
    AL_OP      = 0x08,
} port_al_state_t;

void            port_ecat_get_outputs(uint8_t *buf, uint16_t len);
void            port_ecat_set_inputs(const uint8_t *buf, uint16_t len);
port_al_state_t port_ecat_al_state(void);
bool            port_ecat_wd_expired(void);   /* SM 看门狗超时=主站失联 */

#endif /* APP_PORT_H */
