/**
 * ============================================================================
 *  ecat_slv.c — 最小 EtherCAT 从站协议栈实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. AL 迁移表（结构体+函数指针）：所有合法迁移一目了然；目标状态未知
 *      -> 设 AL Status Code 并拒绝确认（主站会收到迁移失败原因）。
 *   2. PDI 确认语义：迁移处理后写 AL Control(0x0120)=目标值 ——
 *      SafeOp->Op 必须 PDI 确认才会真正切换（EtherCAT 协议规定）。
 *   3. SM2/SM3 缓冲地址/长度从 ESC 寄存器动态读取（0x0820/0x0828），
 *      不写死——SII 改布局时本文件零改动。
 *   4. 看门狗：SM2/SM3 状态字节 bit2 任一触发 = 主站失联 → 安全输出。
 * ============================================================================
 */
#include <string.h>
#include "ecat_slv.h"
#include "esc_if.h"
#include "esc_regs.h"
#include "ecat_mb.h"
#include "app_port.h"
#include "app_log.h"

static uint16_t s_sm2_addr, s_sm2_len;
static uint16_t s_sm3_addr, s_sm3_len;
static bool     s_wd_ok = true;
static uint8_t  s_al_state;                     /* 缓存的 AL Status 码 */

/* ---------------- AL 迁移动作（进入目标状态时执行） ---------------- */
typedef void (*al_action_fn)(uint8_t from, uint8_t to);

static void act_to_preop(uint8_t from, uint8_t to)
{
    (void)from; (void)to;
    LOG_I("ecat", "-> PREOP");
}

static void act_to_safeop(uint8_t from, uint8_t to)
{
    (void)from; (void)to;
    uint8_t zero[8] = {0};
    esc_write_block(s_sm2_addr, zero, (uint16_t)(s_sm2_len < 8u ? s_sm2_len : 8u));
    LOG_I("ecat", "-> SAFEOP");
}

static void act_to_op(uint8_t from, uint8_t to)
{
    (void)from; (void)to;
    LOG_I("ecat", "-> OP (cycle live)");
}

static void act_to_init(uint8_t from, uint8_t to)
{
    (void)from; (void)to;
    uint8_t zero[8] = {0};
    esc_write_block(s_sm2_addr, zero, (uint16_t)(s_sm2_len < 8u ? s_sm2_len : 8u));
    LOG_I("ecat", "-> INIT");
}

typedef struct
{
    uint8_t       from;
    uint8_t       to;
    al_action_fn  action;
} al_trans_t;

/* 合法迁移表（EtherCAT 规定：任意态->INIT/PREOP/SAFEOP；仅 SAFEOP->OP） */
static const al_trans_t s_trans[] = {
    { 0xFF, 0x01, act_to_init   },      /* 任意 -> INIT   (0xFF 通配) */
    { 0xFF, 0x02, act_to_preop  },
    { 0xFF, 0x04, act_to_safeop },
    { 0x04, 0x08, act_to_op     },      /* 仅 SAFEOP -> OP */
};

static void al_transition(uint8_t from, uint8_t to)
{
    for (uint32_t i = 0; i < sizeof(s_trans) / sizeof(s_trans[0]); i++)
    {
        if ((s_trans[i].from == from || s_trans[i].from == 0xFFu) &&
            s_trans[i].to == to) {
            s_trans[i].action(from, to);
            s_al_state = to;
            esc_write16(ESC_REG_AL_CONTROL, to);        /* PDI 确认 */
            return;
        }
    }
    /* 非法目标状态：写 AL Status Code 拒绝（主站读 0x0134 可见原因） */
    esc_write16(ESC_REG_AL_STATUS_CODE, ESC_AL_CODE_UNKNOWN_STATE);
    LOG_W("ecat", "unsupported AL target %02X (from %02X)", to, from);
}

/* ---------------- 初始化 ---------------- */
void ecat_slv_dc_init(uint32_t cycle_ns)
{
    esc_write32(ESC_REG_SYNC0_CYCLE, cycle_ns);
    esc_write16(ESC_REG_DC_ACT, 0x01u);         /* 使能 SYNC0 [B] */
    LOG_I("ecat", "DC sync0 cycle=%uns", (unsigned long)cycle_ns);
}

void ecat_slv_init(void)
{
    uint32_t sm2 = esc_read32(ESC_REG_SM(ESC_SM_IDX_OUT));
    uint32_t sm3 = esc_read32(ESC_REG_SM(ESC_SM_IDX_IN));

    s_sm2_addr = (uint16_t)(sm2 & 0xFFFFu);
    s_sm2_len  = (uint16_t)((sm2 >> 16) & 0xFFFFu);
    s_sm3_addr = (uint16_t)(sm3 & 0xFFFFu);
    s_sm3_len  = (uint16_t)((sm3 >> 16) & 0xFFFFu);
    s_al_state = (uint8_t)esc_read16(ESC_REG_AL_STATUS);

    /* 过程数据看门狗: 100us 基准 x 分频 100 = 10ms/单位, 10 单位 = 100ms [B] */
    esc_write16(ESC_REG_WD_DIVIDER, 100u);
    esc_write16(ESC_REG_SM_WD_TIME, 10u);

    /* AL 事件掩码: AL控制 + SM看门狗 + SM0..SM3 */
    esc_write16(ESC_REG_AL_EVENT_MASK,
                (uint16_t)(ESC_EVT_AL_CONTROL | ESC_EVT_SM_WD |
                           ESC_EVT_SM0 | ESC_EVT_SM1 | ESC_EVT_SM2 | ESC_EVT_SM3));

    ecat_mb_init();

    LOG_I("ecat", "slv init: sm2 %04X/%u sm3 %04X/%u al=%02X",
          s_sm2_addr, s_sm2_len, s_sm3_addr, s_sm3_len, s_al_state);
}

/* ---------------- IRQ 服务：AL 事件处理 ---------------- */
void ecat_slv_service(void)
{
    uint32_t evt = esc_read32(ESC_REG_AL_EVENT);

    if (evt & ESC_EVT_AL_CONTROL)
    {
        uint16_t req = esc_read16(ESC_REG_AL_CONTROL);
        uint16_t sta = esc_read16(ESC_REG_AL_STATUS);
        if (req != sta)
        {
            al_transition((uint8_t)sta, (uint8_t)req);
        }
    }

    if (evt & ESC_EVT_SM0)
    {
        ecat_mb_receive();                      /* 主站邮箱请求 -> OD -> 应答 */
    }

    if (evt & ESC_EVT_SM_WD)
    {
        uint32_t sm2 = esc_read32(ESC_REG_SM(ESC_SM_IDX_OUT));
        uint32_t sm3 = esc_read32(ESC_REG_SM(ESC_SM_IDX_IN));
        bool trig = ((ESC_SM_STATUS(sm2) & ESC_SM_STS_WD_TRIG) != 0u) ||
                    ((ESC_SM_STATUS(sm3) & ESC_SM_STS_WD_TRIG) != 0u);
        if (trig && s_wd_ok)
        {
            LOG_W("ecat", "SM watchdog triggered -> safe outputs");
        }
        s_wd_ok = !trig;
    }
}

bool ecat_slv_wd_ok(void)
{
    return s_wd_ok;
}

/* ---------------- port_ecat 四接口真实现（替换 port_ecat_stub.c） ---------------- */
void port_ecat_get_outputs(uint8_t *buf, uint16_t len)
{
    esc_read_block(s_sm2_addr, buf, (uint16_t)(len < s_sm2_len ? len : s_sm2_len));
}

void port_ecat_set_inputs(const uint8_t *buf, uint16_t len)
{
    esc_write_block(s_sm3_addr, buf, (uint16_t)(len < s_sm3_len ? len : s_sm3_len));
}

port_al_state_t port_ecat_al_state(void)
{
    if (!s_wd_ok)
    {
        return AL_UNKNOWN;                      /* 失联期间视同不可信 */
    }
    switch (s_al_state)
    {
    case 0x01u: return AL_INIT;
    case 0x02u: return AL_PREOP;
    case 0x04u: return AL_SAFEOP;
    case 0x08u: return AL_OP;
    default:    return AL_UNKNOWN;
    }
}

bool port_ecat_wd_expired(void)
{
    return !s_wd_ok;
}
