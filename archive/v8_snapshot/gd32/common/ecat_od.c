/**
 * ============================================================================
 *  ecat_od.c — 对象字典实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 三类数据源用同一张表表达：立即数 / 参数(param_*) / 动态量(读钩子)。
 *   2. 0x2000 段映射参数表：SDO 写=param_set(带范围检查)，**不自动 commit**
 *      ——落盘由业务决定(掉电才写 Flash)，主站改参后用 0x2001:0 触发 commit。
 *   3. 只支持"快速传输"(数据<=4B)：本 OD 全部为 u8/u16/u32，天然满足；
 *      分段传输留待需要字符串对象时再加。
 * ============================================================================
 */
#include <string.h>
#include "ecat_od.h"
#include "app_param.h"
#include "app_key.h"
#include "app_state.h"
#include "app_error.h"
#include "app_buzzer.h"

/* 动态量读取回调：返回 true=已填充 */
typedef bool (*od_read_fn_t)(uint8_t sub, uint32_t *val);
typedef bool (*od_write_fn_t)(uint8_t sub, uint32_t val);

typedef enum { OD_U8, OD_U16, OD_U32 } od_type_t;

typedef struct
{
    uint16_t     idx;
    uint8_t      sub;
    od_type_t    type;
    bool         ro;
    const char  *name;
    uint32_t     cval;          /* 立即数(ro 项用) */
    od_read_fn_t  on_read;      /* 动态读(NULL=用 cval) */
    od_write_fn_t on_write;     /* 动态写(NULL=拒写) */
} od_ent_t;

static bool rd_identity(uint8_t sub, uint32_t *val)
{
    switch (sub)
    {
    case 1: *val = 0x00000064u; return true;    /* VID 与 SII/ESI 一致 */
    case 2: *val = 0x00000001u; return true;    /* PID */
    case 3: *val = 0x00000001u; return true;    /* Revision */
    default: return false;
    }
}

static bool rd_status(uint8_t sub, uint32_t *val)
{
    uint8_t keys = (uint8_t)((app_key_pressed_raw(KEY_ID_1) ? 0x01u : 0u) |
                             (app_key_pressed_raw(KEY_ID_2) ? 0x02u : 0u));
    switch (sub)
    {
    case 1: *val = keys;                    return true;    /* 0x6000:01 按键 */
    case 2: *val = (uint32_t)app_state_get(); return true;  /* 0x6000:02 状态 */
    default: return false;
    }
}

static bool wr_buzzer(uint8_t sub, uint32_t val)
{
    (void)sub;
    if (val == 1u)
    {
        app_buzzer_play(BUZZ_ONCE);             /* 与过程映像同语义: 边沿触发 */
    }
    return true;
}

static const od_ent_t s_od[] = {
    { 0x1000, 0, OD_U32, true,  "DeviceType",   0x00050000u, NULL, NULL },
    { 0x1009, 0, OD_U32, true,  "HwVersion",    0x00000001u, NULL, NULL },
    { 0x100A, 0, OD_U32, true,  "SwVersion",    0x00060000u, NULL, NULL }, /* V6.0 */
    { 0x1018, 1, OD_U32, true,  "VendorId",     0, rd_identity, NULL },
    { 0x1018, 2, OD_U32, true,  "ProductId",    0, rd_identity, NULL },
    { 0x1018, 3, OD_U32, true,  "Revision",     0, rd_identity, NULL },
    { 0x6000, 1, OD_U8,  true,  "KeyState",     0, rd_status,   NULL },
    { 0x6000, 2, OD_U8,  true,  "AppState",     0, rd_status,   NULL },
    { 0x7000, 1, OD_U8,  false, "BuzzerReq",    0, NULL,        wr_buzzer },
};

#define OD_NUM (sizeof(s_od) / sizeof(s_od[0]))

static const od_ent_t *od_find(uint16_t idx, uint8_t sub)
{
    for (uint32_t i = 0; i < OD_NUM; i++)
    {
        if (s_od[i].idx == idx && s_od[i].sub == sub)
        {
            return &s_od[i];
        }
    }
    /* 0x2000 段: 参数表动态映射 */
    if (idx >= 0x2000u && idx < 0x2000u + PID_NUM && sub == 0u)
    {
        return NULL;                            /* 走专用路径 */
    }
    return NULL;
}

static uint8_t od_sizeof(od_type_t t)
{
    return (t == OD_U8) ? 1u : (t == OD_U16) ? 2u : 4u;
}

bool od_read(uint16_t idx, uint8_t sub, uint8_t *buf, uint16_t *len, uint32_t *abort)
{
    /* 参数表段 0x2000+i */
    if (idx >= 0x2000u && idx < 0x2000u + PID_NUM)
    {
        if (sub != 0u) { *abort = OD_ABORT_NOT_EXIST; return false; }
        uint16_t v = param_get((param_id_t)(idx - 0x2000u));
        memcpy(buf, &v, 2u);
        *len = 2u;
        return true;
    }

    const od_ent_t *e = od_find(idx, sub);
    if (e == NULL)
    {
        *abort = OD_ABORT_NOT_EXIST;
        return false;
    }

    uint32_t val = e->cval;
    if (e->on_read != NULL)
    {
        if (!e->on_read(sub, &val))
        {
            *abort = OD_ABORT_NOT_EXIST;
            return false;
        }
    }
    uint8_t n = od_sizeof(e->type);
    memcpy(buf, &val, n);
    *len = n;
    return true;
}

bool od_write(uint16_t idx, uint8_t sub, const uint8_t *buf, uint16_t len, uint32_t *abort)
{
    /* 参数表段 0x2000+i: 范围检查在 param_set */
    if (idx >= 0x2000u && idx < 0x2000u + PID_NUM)
    {
        if (sub != 0u || len != 2u) { *abort = OD_ABORT_RANGE; return false; }
        uint16_t v;
        memcpy(&v, buf, 2u);
        if (!param_set((param_id_t)(idx - 0x2000u), v))
        {
            *abort = OD_ABORT_RANGE;
            return false;
        }
        if (idx == 0x2001u)
        {
            /* 0x2001 = KEY_DEBOUNCE_MS 同步按键模块? 无需: 读时取 */
        }
        return true;
    }

    /* commit 命令对象: 0x2001 不存在, 用 0x2FFF 写非 0 = commit */
    if (idx == 0x2FFFu && sub == 0u && len == 2u)
    {
        uint16_t v;
        memcpy(&v, buf, 2u);
        (void)param_commit();
        (void)v;
        return true;
    }

    const od_ent_t *e = od_find(idx, sub);
    if (e == NULL)
    {
        *abort = OD_ABORT_NOT_EXIST;
        return false;
    }
    if (e->ro)
    {
        *abort = OD_ABORT_RO_WRITE;
        return false;
    }
    if (e->on_write == NULL)
    {
        *abort = OD_ABORT_RANGE;
        return false;
    }

    uint32_t val = 0;
    memcpy(&val, buf, (len < 4u) ? len : 4u);
    if (!e->on_write(sub, val))
    {
        *abort = OD_ABORT_RANGE;
        return false;
    }
    return true;
}
