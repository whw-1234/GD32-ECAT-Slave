/**
 * ============================================================================
 *  bsp_blackbox.h — 故障黑匣子（内部 Flash 扇区 10 环形记录）
 * ----------------------------------------------------------------------------
 *  记录内容: 时间戳/错误码/AL 状态/母线快照(预留)——现场售后排障依据。
 *  写入时机: error_raise(FAULT 级)时由错误管理器调用；断电可读。
 * ============================================================================
 */
#ifndef BSP_BLACKBOX_H
#define BSP_BLACKBOX_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t magic;         /* 0x424F5831 'BOX1' */
    uint32_t tick_ms;
    uint32_t err_code;
    uint8_t  al_state;
    uint8_t  reserved[3];
} blackbox_rec_t;

void bsp_blackbox_init(void);                   /* 扫描环形头指针 */
void bsp_blackbox_write(uint32_t err_code, uint8_t al_state);
uint8_t bsp_blackbox_count(void);               /* 有效记录数(最多 32) */
bool bsp_blackbox_read(uint8_t idx, blackbox_rec_t *rec);  /* idx: 0=最新 */

#endif /* BSP_BLACKBOX_H */
