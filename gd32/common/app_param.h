/**
 * ============================================================================
 *  app_param.h — 参数表：ID 寻址 + 范围检查 + 双区掉电安全存储
 * ----------------------------------------------------------------------------
 *  序列化格式（每槽，小端按本机内存布局）:
 *    [版本 u16][CRC16 u16][数据 u16 x PID_NUM]  共 PARAM_BLOB_SIZE 字节
 *  加载策略: 槽A -> 校验失败 -> 槽B -> 再失败 -> 全默认值（继续运行不阻塞）。
 *  提交策略: 写当前槽 -> 回读校验 -> 失败则写另一槽。
 * ============================================================================
 */
#ifndef APP_PARAM_H
#define APP_PARAM_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    PID_LOG_LEVEL = 0,      /* 日志级别 0..3           */
    PID_KEY_DEBOUNCE_MS,    /* 按键消抖 10..200        */
    PID_KEY_LONG_MS,        /* 长按阈值 200..5000      */
    PID_BUZZ_ON_BOOT,       /* 开机提示音 0/1          */
    PID_NUM,
} param_id_t;

void      param_init(void);                 /* 加载+校验+回滚，永不失败阻塞 */
uint16_t  param_get(param_id_t id);
bool      param_set(param_id_t id, uint16_t val);  /* 范围检查，RAM 生效 */
bool      param_commit(void);               /* 落盘（双区） */
void      param_factory_reset(void);        /* 恢复默认（RAM），commit 落盘 */
const char *param_name(param_id_t id);
bool      param_corrupt_on_boot(void);      /* 自检用：本次加载是否损坏过 */

#endif /* APP_PARAM_H */
