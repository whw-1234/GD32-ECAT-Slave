/**
 * ============================================================================
 *  app_param.c — 参数表实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 参数三要素集中在 s_desc[]：名字/默认值/上下限。新增参数 = 加枚举 +
 *      加一行表项，其余代码零改动。
 *   2. CRC16-CCITT(FALSE) 算完整 blob 再存；加载时先验 CRC 再用数据——
 *      "先验后用"是掉电安全的第一原则。
 *   3. 双区交替：load 任一槽有效即用；commit 只写一个槽，下次 commit 写
 *      另一个槽（s_slot_flip 翻转）。单槽写坏不会同时毁掉两槽。
 * ============================================================================
 */
#include <stddef.h>
#include <string.h>
#include "app_param.h"
#include "app_port.h"
#include "app_log.h"

#define PARAM_VERSION 0x0001u

typedef struct
{
    const char *name;
    uint16_t    def;
    uint16_t    min;
    uint16_t    max;
} param_desc_t;

static const param_desc_t s_desc[PID_NUM] = {
    { "log_level",     1u,    0u,   3u    },     /* PID_LOG_LEVEL      */
    { "key_debounce",  30u,   10u,  200u  },     /* PID_KEY_DEBOUNCE_MS */
    { "key_long_ms",   1000u, 200u, 5000u },     /* PID_KEY_LONG_MS    */
    { "buzz_on_boot",  1u,    0u,   1u    },     /* PID_BUZZ_ON_BOOT   */
};

static uint16_t s_val[PID_NUM];
static bool     s_corrupt;              /* 本次上电加载是否发生过损坏 */
static uint8_t  s_slot_flip;            /* 下次 commit 写哪个槽 */
static uint16_t s_last_seq;             /* 最新有效写入的序号 */

/* CRC16-CCITT-FALSE: poly 0x1021, init 0xFFFF */
static uint16_t crc16(const uint8_t *d, uint32_t n)
{
    uint16_t crc = 0xFFFFu;
    for (uint32_t i = 0; i < n; i++)
    {
        crc ^= (uint16_t)((uint16_t)d[i] << 8);
        for (uint8_t b = 0; b < 8u; b++)
        {
            crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ 0x1021u)
                                  : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

typedef struct
{
    uint16_t version;
    uint16_t seq;           /* 写入序号(回绕感知比较)，解决"两槽都有效取哪份" */
    uint16_t crc;
    uint16_t data[PID_NUM];
} param_blob_t;

#define PARAM_BLOB_SIZE (sizeof(param_blob_t))

static bool slot_valid(uint8_t slot, uint16_t **out, uint16_t *out_seq)
{
    static param_blob_t blob;                       /* static: 避免大栈帧 */
    if (!port_param_read_slot(slot, (uint8_t *)&blob, (uint16_t)PARAM_BLOB_SIZE))
    {
        return false;
    }
    if (blob.version != PARAM_VERSION)
    {
        return false;
    }
    uint16_t crc = crc16((const uint8_t *)blob.data, (uint32_t)sizeof(blob.data));
    if (crc != blob.crc)
    {
        return false;
    }
    *out     = blob.data;
    *out_seq = blob.seq;
    return true;
}

/* 回绕感知的新旧比较：a 比 b 新返回 true（差值落在前半圆） */
static bool seq_newer(uint16_t a, uint16_t b)
{
    return (uint16_t)(uint16_t)(a - b) < 0x8000u && a != b;
}

void param_init(void)
{
    uint16_t *data = NULL;
    uint16_t seq0 = 0u, seq1 = 0u;
    bool     ok0, ok1;
    s_corrupt = false;

    ok0 = slot_valid(0u, &data, &seq0);
    if (ok0)
    {
        s_last_seq = seq0;
    }
    ok1 = slot_valid(1u, &data, &seq1);
    if (ok1 && (!ok0 || seq_newer(seq1, seq0)))
    {
        s_last_seq = seq1;                          /* 槽1更新 -> 下次写槽0 */
        s_slot_flip = 0u;
    }
    else if (ok0)
    {
        s_slot_flip = 1u;
    }
    else
    {
        s_corrupt  = true;
        s_slot_flip = 0u;
        s_last_seq  = 0u;
        LOG_W("param", "both slots invalid, using defaults");
    }

    for (uint32_t i = 0; i < PID_NUM; i++)
    {
        s_val[i] = (data != NULL) ? data[i] : s_desc[i].def;
        /* 边界兜底：数据合法但超范围（版本升级/手改）也回默认 */
        if (s_val[i] < s_desc[i].min || s_val[i] > s_desc[i].max)
        {
            s_val[i]   = s_desc[i].def;
            s_corrupt = true;
        }
    }
    if (s_corrupt)
    {
        LOG_W("param", "fallback applied, check params");
    }
}

uint16_t param_get(param_id_t id)
{
    return (id < PID_NUM) ? s_val[id] : 0u;
}

bool param_set(param_id_t id, uint16_t val)
{
    if (id >= PID_NUM || val < s_desc[id].min || val > s_desc[id].max)
    {
        return false;
    }
    s_val[id] = val;
    return true;
}

bool param_commit(void)
{
    static param_blob_t blob;                       /* static: 避免大栈帧 */
    blob.version = PARAM_VERSION;
    blob.seq     = (uint16_t)(s_last_seq + 1u);
    for (uint32_t i = 0; i < PID_NUM; i++)
    {
        blob.data[i] = s_val[i];
    }
    blob.crc = crc16((const uint8_t *)blob.data, (uint32_t)sizeof(blob.data));

    uint8_t slot = s_slot_flip;
    bool ok = port_param_write_slot(slot, (const uint8_t *)&blob,
                                    (uint16_t)PARAM_BLOB_SIZE)
           && port_param_read_slot(slot, (uint8_t *)&blob,
                                   (uint16_t)PARAM_BLOB_SIZE)
           && (blob.crc == crc16((const uint8_t *)blob.data,
                                 (uint32_t)sizeof(blob.data)));
    if (!ok)
    {
        /* 该槽坏 -> 换槽重试 */
        slot ^= 1u;
        ok = port_param_write_slot(slot, (const uint8_t *)&blob,
                                   (uint16_t)PARAM_BLOB_SIZE);
    }
    if (ok)
    {
        s_slot_flip = (uint8_t)(slot ^ 1u);         /* 下次写另一槽 */
        s_last_seq  = blob.seq;
    }
    LOG_I("param", "commit slot%u %s", slot, ok ? "ok" : "FAIL");
    return ok;
}

void param_factory_reset(void)
{
    for (uint32_t i = 0; i < PID_NUM; i++)
    {
        s_val[i] = s_desc[i].def;
    }
}

const char *param_name(param_id_t id)
{
    return (id < PID_NUM) ? s_desc[id].name : "?";
}

bool param_corrupt_on_boot(void)
{
    return s_corrupt;
}
