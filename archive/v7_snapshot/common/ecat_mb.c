/**
 * ============================================================================
 *  ecat_mb.c — CoE 邮箱协议实现
 * ----------------------------------------------------------------------------
 *  帧结构:
 *    邮箱头 4B: [0-1] 长度(11b, LE)  [2-3] 地址(10b)+通道(4b: 2=CoE)+类型(4b: 1=SDO 请求/应答)
 *    CoE 头:    [4] 服务(2b=InitiateDown/Up, bit5=size indicated)  [5] 命令字
 *               [6-7] Index(LE)  [8] SubIndex  [9..] 数据
 *  SDO 命令字(bits): bit0-1 = 下载(1)/上传(2); bit2=expedited; bit3=size indicated;
 *                    bit4=complete access(不支持->abort)
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 应答帧头部"长度"字段按实际数据回填——长度错了主站会整帧丢弃。
 *   2. AU 交替位：首版只告警（[B]），不拒收——先打通，实测后收紧。
 * ============================================================================
 */
#include <string.h>
#include "ecat_mb.h"
#include "ecat_od.h"
#include "esc_if.h"
#include "esc_regs.h"
#include "app_log.h"

static uint16_t s_sm0_addr, s_sm0_len;
static uint16_t s_sm1_addr, s_sm1_len;

void ecat_mb_init(void)
{
    uint32_t sm0 = esc_read32(ESC_REG_SM(0u));
    uint32_t sm1 = esc_read32(ESC_REG_SM(1u));
    s_sm0_addr = (uint16_t)(sm0 & 0xFFFFu);
    s_sm0_len  = (uint16_t)((sm0 >> 16) & 0xFFFFu);
    s_sm1_addr = (uint16_t)(sm1 & 0xFFFFu);
    s_sm1_len  = (uint16_t)((sm1 >> 16) & 0xFFFFu);
    LOG_I("mbx", "sm0 %04X/%u sm1 %04X/%u", s_sm0_addr, s_sm0_len, s_sm1_addr, s_sm1_len);
}

/* 收到一帧 CoE-SDO 请求，组装应答 */
static uint16_t mb_sdo_handle(const uint8_t *req, uint16_t req_len, uint8_t *rsp)
{
    uint8_t  cmd  = req[5];
    uint16_t idx  = (uint16_t)(req[6] | (req[7] << 8));
    uint8_t  sub  = req[8];
    uint32_t abort = OD_ABORT_NONE;
    uint16_t rsp_len;

    if ((cmd & 0x10u) != 0u)
    {
        /* complete access 不支持 */
        goto abort_reply;
    }

    if ((cmd & 0x03u) == 0x01u)
    {
        /* Download(主站->从站写) */
        bool expedited = (cmd & 0x02u) != 0u;
        if (!expedited)
        {
            abort = OD_ABORT_TOO_LARGE;         /* 分段下载不支持 */
            goto abort_reply;
        }
        uint8_t nbytes = (uint8_t)(4u - ((cmd >> 2) & 0x03u));  /* bit2-3 编码长度 */
        if (!od_write(idx, sub, &req[9], nbytes, &abort))
        {
            goto abort_reply;
        }
        /* 应答: 同命令字回显(6..9 字节) */
        memcpy(rsp, req, 10u);
        rsp_len = 10u;
    }
    else if ((cmd & 0x03u) == 0x02u)
    {
        /* Upload(主站读) */
        uint8_t data[4];
        uint16_t dlen = 4u;
        if (!od_read(idx, sub, data, &dlen, &abort))
        {
            goto abort_reply;
        }
        memcpy(&rsp[0], &req[0], 10u);          /* 头部回显 */
        rsp[5] = 0x43u;                         /* Initiate Upload Reply: cmd=2|size_ind|exp */
        memcpy(&rsp[9], data, dlen);
        rsp_len = (uint16_t)(9u + dlen);
    }
    else
    {
        abort = OD_ABORT_NOT_EXIST;             /* 不认识的命令 */
        goto abort_reply;
    }

    return rsp_len;                             /* 头部由调用者统一填写 */

abort_reply:
    /* SDO Abort: CoE 部分 = 服务(1B)+命令(1B)+Index(2B)+Sub(1B)+AbortCode(4B) */
    rsp[4] = 0x04u;                             /* CoE 服务=4(Abort) */
    rsp[5] = 0x40u;                             /* 命令字=0x40 abort */
    rsp[6] = (uint8_t)(idx & 0xFFu);
    rsp[7] = (uint8_t)(idx >> 8);
    rsp[8] = sub;
    memcpy(&rsp[9], &abort, 4u);
    return 13u;
}

void ecat_mb_receive(void)
{
    static uint8_t rx[64];
    static uint8_t tx[64];
    uint16_t coe_len;
    uint16_t rsp_len;

    if (s_sm0_len == 0u || s_sm0_len > sizeof(rx))
    {
        return;
    }
    esc_read_block(s_sm0_addr, rx, s_sm0_len);

    coe_len = (uint16_t)(rx[0] | ((rx[1] & 0x07u) << 8));
    if (coe_len < 6u || coe_len > (uint16_t)(s_sm0_len - 4u))
    {
        LOG_W("mbx", "bad length %u", coe_len);
        return;
    }
    if (((rx[3] >> 2) & 0x0Fu) != 2u)
    {
        /* 通道非 CoE */
        LOG_W("mbx", "channel %u not CoE", (rx[3] >> 2) & 0x0Fu);
        return;
    }

    rsp_len = mb_sdo_handle(&rx[4], coe_len, &tx[4]);

    /* 邮箱头 4B: 长度11b | 地址10b | 通道4b(CoE=2) | 类型2b(应答=1)   [B] 位序按 ETG.1000.5 */
    uint16_t coe_out = (uint16_t)(rsp_len - 4u);
    uint16_t hdr1 = (uint16_t)((2u << 10) | (1u << 14));
    tx[0] = (uint8_t)(coe_out & 0xFFu);
    tx[1] = (uint8_t)((coe_out >> 8) & 0x07u);
    tx[2] = (uint8_t)(hdr1 & 0xFFu);
    tx[3] = (uint8_t)(hdr1 >> 8);

    esc_write_block(s_sm1_addr, tx, rsp_len);
}
