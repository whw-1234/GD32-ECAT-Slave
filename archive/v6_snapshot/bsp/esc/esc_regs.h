/**
 * ============================================================================
 *  esc_regs.h — ESC(LAN9252) 寄存器映射（EtherCAT 寄存器空间）
 * ----------------------------------------------------------------------------
 *  依据: ETG.1000.4 寄存器布局 + LAN9252 数据手册。
 *  ⚠ 标注 [B] 的值需 bring-up 实测核对（见 DOC/bringup.md 清单）。
 *  访问方式: bsp/esc/esc_hw.c 经 SPI PDI 命令(0x02/0x03 + 16位地址)读写。
 * ============================================================================
 */
#ifndef ESC_REGS_H
#define ESC_REGS_H

#include <stdbool.h>
#include <stdint.h>

/* ---------------- 身份 ---------------- */
#define ESC_REG_TYPE            0x0000u     /* ESC Type, 16bit, LAN9252 期望 0x8813 [B] */
#define ESC_REG_VENDOR_ID       0x0010u     /* 32bit [B] Microchip/SMSC 0x0000064B */
#define ESC_REG_PRODUCT_CODE    0x0014u     /* 32bit [B] LAN9252 0x00001125? 实测定 */
#define ESC_REG_REVISION        0x0018u     /* 32bit */
#define ESC_REG_SERIAL          0x001Cu     /* 32bit */

/* ---------------- DL / AL ---------------- */
#define ESC_REG_DL_STATUS       0x0110u     /* 16bit: bit0=链路A? bit1=链路B [B] */
#define ESC_REG_AL_CONTROL      0x0120u     /* 16bit RW: 主站/PDI 双方写 */
#define ESC_REG_AL_STATUS       0x0130u     /* 16bit RO */
#define ESC_REG_AL_STATUS_CODE  0x0134u     /* 16bit RO: 转换失败错误码 */
#define ESC_REG_PDI_CONTROL     0x0140u     /* 16bit */
#define ESC_REG_AL_EVENT        0x0220u     /* 32bit RO, 读清 */
#define ESC_REG_AL_EVENT_MASK   0x0204u     /* 16bit RW */

/* AL 事件位（[B] 布局按 ETG.1000.4 Table；bit8..11 = SM0..3 过程数据事件） */
#define ESC_EVT_DC              (1u << 0)
#define ESC_EVT_AL_CONTROL      (1u << 2)
#define ESC_EVT_SM_WD           (1u << 4)
#define ESC_EVT_SM0             (1u << 8)
#define ESC_EVT_SM1             (1u << 9)
#define ESC_EVT_SM2             (1u << 10)
#define ESC_EVT_SM3             (1u << 11)

/* ---------------- 看门狗 ---------------- */
#define ESC_REG_WD_DIVIDER      0x0400u     /* 16bit: 100us 单位计数基准 */
#define ESC_REG_SM_WD_TIME      0x0410u     /* 16bit: 过程数据看门狗(主站侧) */
#define ESC_REG_PDI_WD_TIME     0x0420u     /* 16bit: PDI 看门狗(本方案禁用, 见 SII) */

/* ---------------- DC 分布式时钟 / SYNC0 ---------------- */
#define ESC_REG_DC_SYSTIME      0x0900u     /* 64bit 系统时间 */
#define ESC_REG_DC_ACT          0x0980u     /* 8bit 激活: bit0=SYNC0 en, bit1=SYNC1 en [B] */
#define ESC_REG_SYNC0_CYCLE     0x09A0u     /* 32bit SYNC0 周期(ns) [B] */

/* ---------------- SyncManager（每个 8 字节：n=0..3） ---------------- */
#define ESC_REG_SM(n)           (0x0810u + (n) * 8u)
#define ESC_SM_PHYS_ADDR(w)     ((w) & 0xFFFFu)          /* word0: 物理地址 */
#define ESC_SM_LENGTH(w)        (((w) >> 16) & 0xFFFFu)  /* word1: 长度 */
#define ESC_SM_STATUS(w)        (((w) >> 8) & 0xFFu)     /* byte2(读回): bit2=WD触发 */
#define ESC_SM_CTRL(w)          (((w) >> 16) & 0xFFu)    /* word2 低字节: 控制位 */

/* SyncManager 状态位 */
#define ESC_SM_STS_WD_TRIG      0x04u       /* 看门狗触发 */
#define ESC_SM_STS_READ_EN      0x08u       /* 已启用 */

/* ---------------- EEPROM（SII）访问寄存器 ---------------- */
#define ESC_REG_EEP_CMD         0x0502u     /* 16bit: 命令+忙标志 */
#define ESC_REG_EEP_ADDR        0x0504u     /* 16bit: 地址(字) */
#define ESC_REG_EEP_DATA        0x0508u     /* 32bit: 数据 */

/* ---------------- AL 状态码（部分常用） ---------------- */
#define ESC_AL_CODE_NO_ERR          0x0000u
#define ESC_AL_CODE_UNKNOWN_STATE   0x0001u
#define ESC_AL_CODE_UNSUPPORTED     0x000Eu
#define ESC_AL_CODE_NO_VALID_CONFIG 0x0011u
#define ESC_AL_CODE_INVALID_SM      0x0015u

/* ---------------- SM 索引约定（本板 SII 布局） ---------------- */
#define ESC_SM_IDX_OUT          2u          /* SM2 = 主站->从站 (RxPDO) */
#define ESC_SM_IDX_IN           3u          /* SM3 = 从站->主站 (TxPDO) */

#endif /* ESC_REGS_H */
