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
#include <stdint.h>

/* --- 时间：APP 内唯一时间来源（毫秒 tick，允许回绕） --- */
uint32_t port_time_ms(void);

/* --- 输入 --- */
bool port_key_pressed(uint8_t idx);        /* idx: 0..KEY_NUM-1，true=按下 */

/* --- 输出 --- */
void port_beep_set(bool on);               /* 蜂鸣器电平（高=响） */

/* --- 日志传输 --- */
void port_log_out(const char *data, uint16_t len);

/* --- 参数区：驱动层提供两个等大小槽的读写（含擦除），策略在 APP 层 ---
 * V2 参数序列化: {版本u16, CRC16u16, 数据[]u16}，总长 PARAM_BLOB_SIZE
 */
#define PARAM_SLOT_NUM   2u
#define PARAM_SLOT_SIZE  256u
bool port_param_read_slot(uint8_t slot, uint8_t *buf, uint16_t len);
bool port_param_write_slot(uint8_t slot, const uint8_t *buf, uint16_t len);

#endif /* APP_PORT_H */
