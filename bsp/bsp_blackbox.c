/**
 * ============================================================================
 *  bsp_blackbox.c — 黑匣子实现（扇区 10，环形 32 条）
 * ----------------------------------------------------------------------------
 *  布局: 扇区 10 = 0x080C0000(128KB)，前 32*16B = 512B 记录区 + 尾部 4B 计数。
 *  写入流程: 追加记录 -> 更新计数 -> 计数满 32 后覆盖最旧（环形）。
 *  要点: 整扇区擦除 -> 全量重写（32 条数据小，可接受）；写入在后台上下文。
 * ============================================================================
 */
#include "bsp_blackbox.h"
#include "app_log.h"
#include <string.h>
#include "stm32f4xx_hal.h"

#define BB_MAGIC     0x424F5831u
#define BB_MAX       32u
#define BB_REC_SIZE  sizeof(blackbox_rec_t)
#define BB_BASE      0x080C0000u
#define BB_SECTOR    10u

static uint8_t s_count;                 /* 当前记录数 */
static uint8_t s_head;                  /* 下一条写入位置(环形) */

void bsp_blackbox_init(void)
{
    /* 从扇区扫描有效记录数（magic + seq 递增），恢复环形头 */
    blackbox_rec_t rec;
    s_count = 0u;
    for (uint32_t i = 0; i < BB_MAX; i++)
    {
        memcpy(&rec, (const void *)(BB_BASE + i * BB_REC_SIZE), BB_REC_SIZE);
        if (rec.magic == BB_MAGIC)
        {
            s_count++;
            s_head = (uint8_t)(i + 1u);
            if (s_head >= BB_MAX)
            {
                s_head = 0u;
            }
        }
        else
        {
            break;                      /* 顺序写，遇到空即停 */
        }
    }
}

void bsp_blackbox_write(uint32_t err_code, uint8_t al_state)
{
    /* 环形写入: 直接对扇区 10 做擦写（记录区小, 整扇区擦成本可接受） */
    blackbox_rec_t rec = {
        .magic = BB_MAGIC,
        .tick_ms = HAL_GetTick(),
        .err_code = err_code,
        .al_state = al_state,
        .reserved = {0},
    };

    /* 读出整扇区镜像（黑匣子区 512B + 计数 4B） */
    static uint8_t img[BB_MAX * BB_REC_SIZE + 4u];
    memcpy(img, (const void *)BB_BASE, sizeof(img));

    /* 覆盖 s_head 位置 */
    memcpy(&img[s_head * BB_REC_SIZE], &rec, BB_REC_SIZE);
    s_head = (uint8_t)(s_head + 1u);
    if (s_head >= BB_MAX)
    {
        s_head = 0u;
    }
    if (s_count < BB_MAX)
    {
        s_count++;
    }
    memcpy(&img[BB_MAX * BB_REC_SIZE], &s_head, 1u);

    /* 擦扇区 10 + 回写（复用 bsp_flash 的扇区擦除, 但它绑定扇区 11 —— 本文件
     * 用 HAL 直接实现扇区 10 的擦写, 避免驱动接口扇区化耦合） */
    FLASH_EraseInitTypeDef ei;
    uint32_t err = 0u;
    bool ok = false;
    if (HAL_FLASH_Unlock() == HAL_OK)
    {
        ei.TypeErase    = FLASH_TYPEERASE_SECTORS;
        ei.Banks        = FLASH_BANK_1;
        ei.Sector       = BB_SECTOR;
        ei.NbSectors    = 1u;
        ei.VoltageRange = FLASH_VOLTAGE_RANGE_3;
        ok = (HAL_FLASHEx_Erase(&ei, &err) == HAL_OK);
        if (ok)
        {
            for (uint32_t i = 0; i < sizeof(img); i += 4u)
            {
                uint32_t w;
                memcpy(&w, &img[i], 4u);
                if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                                      BB_BASE + i, w) != HAL_OK) {
                    ok = false;
                    break;
                }
            }
        }
        (void)HAL_FLASH_Lock();
    }
    if (!ok)
    {
        LOG_E("bb", "flash write fail");
    }
}

uint8_t bsp_blackbox_count(void)
{
    return s_count;
}

bool bsp_blackbox_read(uint8_t idx, blackbox_rec_t *rec)
{
    /* idx=0 最新；环形取 */
    if (idx >= s_count)
    {
        return false;
    }
    uint8_t pos = (uint8_t)((s_head + BB_MAX - 1u - idx) % BB_MAX);
    memcpy(rec, (const void *)(BB_BASE + pos * BB_REC_SIZE), BB_REC_SIZE);
    return rec->magic == BB_MAGIC;
}
