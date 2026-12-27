/**
 * ============================================================================
 *  ecat_od.h — 对象字典（表驱动，SDO 读写入口）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 一张表定义全部 OD 对象：新增对象 = 加一行表项。
 *   2. 数据源三类：立即数(版本/身份)、参数表(param_get/set，与固件同一数据源)、
 *      动态量(按键/状态/心跳，读钩子)。
 *   3. OD 与 SII/过程映像三处一致是铁律（见 app_pimg.h 注释）。
 * ============================================================================
 */
#ifndef ECAT_OD_H
#define ECAT_OD_H

#include <stdbool.h>
#include <stdint.h>

#define OD_ABORT_NONE          0x00000000u
#define OD_ABORT_NOT_EXIST     0x06020002u   /* 对象不存在 */
#define OD_ABORT_RO_WRITE      0x06010002u   /* 写只读对象 */
#define OD_ABORT_RANGE         0x06090030u   /* 值超范围 */
#define OD_ABORT_TOO_LARGE     0x06010002u   /* 数据超长(不支持分段) */

bool od_read(uint16_t idx, uint8_t sub, uint8_t *buf, uint16_t *len, uint32_t *abort);
bool od_write(uint16_t idx, uint8_t sub, const uint8_t *buf, uint16_t len, uint32_t *abort);

#endif /* ECAT_OD_H */
