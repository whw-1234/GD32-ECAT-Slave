/**
 * ============================================================================
 *  ecat_slv.h — 最小 EtherCAT 从站协议栈（IO 从站，无邮箱；V6 加 CoE）
 * ----------------------------------------------------------------------------
 *  职责（全部经 esc_if 访问 ESC，芯片无关）:
 *    1. AL 状态机：处理主站发起的状态迁移（迁移表驱动），PDI 侧确认
 *    2. SM2/SM3 过程数据缓冲读写（即 port_ecat 四接口的真实现）
 *    3. SM 看门狗状态查询（主站失联 → 安全输出）
 *  不负责：邮箱(CoE, V6)、DC(SYNC0, V6)、EEPROM 内容本身（SII 由主站工具烧写）
 * ============================================================================
 */
#ifndef ECAT_SLV_H
#define ECAT_SLV_H

#include <stdbool.h>
#include <stdint.h>

void ecat_slv_init(void);           /* 读 SM 配置/设 AL 事件掩码/设看门狗 */
void ecat_slv_dc_init(uint32_t cycle_ns);   /* DC SYNC0 周期配置(V6) */
void ecat_slv_service(void);        /* ESC IRQ 里调：处理 AL 事件(读清+迁移表) */
bool ecat_slv_wd_ok(void);          /* 过程数据看门狗状态（true=主站活着） */

#endif /* ECAT_SLV_H */
