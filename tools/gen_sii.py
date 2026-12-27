# -*- coding: utf-8 -*-
"""
gen_sii.py — 生成 LAN9252 SII 二进制（烧入板载 M24C16，2048B）
用法: python gen_sii.py [输出路径]   默认 master/esi/gd32_io_slave_sii.bin

⚠ 布局依据 ETG.1000.6；标 [B] 的常量需 bring-up 实测核对（DOC/bringup.md）:
   烧写后用 eepromtool -i 读回，对照 LAN9252 DS "EEPROM Data Layout" 表逐字节核对，
   不符则改本文件常量重新生成。两条烧写路径见 bringup.md。
"""
import struct

OUT_DEFAULT = "master/esi/gd32_io_slave_sii.bin"
SIZE = 2048

# ---------------- 硬件待核常量 [B] ----------------
PDI_CONTROL   = 0x0008      # bit0-7=PDI 类型: 0x08=SPI 从机 [B]
PDI_CONFIG    = 0x0000      # [B]
SYNC_TYPE     = 0x0002      # byte8: 0x01=自由运行, 0x02=DC+SYNC0(V6) [B]
SM2_ADDR      = 0x1100      # 过程输出缓冲物理地址 [B]（与 ESC SM2 寄存器一致）
SM2_SIZE      = 0x0004      # = PIMG_OUT_SIZE
SM3_ADDR      = 0x1180      # 过程输入缓冲物理地址 [B]
SM3_SIZE      = 0x0004      # = PIMG_IN_SIZE
SM_TYPES      = (0x01, 0x02, 0x03, 0x04)   # SM0 邮箱出 / SM1 邮箱入 / SM2 过程出 / SM3 过程入
VENDOR_ID     = 0x00000064  # 自定义 VID（ESI/主站一致即可，无需 ETG 分配）
PRODUCT_CODE  = 0x00000001
REVISION      = 0x00000001
DEV_NAME      = "GD32ECAT"

img = bytearray(SIZE)

def w16(off, val):
    struct.pack_into("<H", img, off, val & 0xFFFF)

def w32(off, val):
    struct.pack_into("<I", img, off, val & 0xFFFFFFFF)

# ---- 固定区: PDI/同步配置（0x0000-0x0007） ----
w16(0x00, PDI_CONTROL)
w16(0x02, PDI_CONFIG)
w16(0x04, 0x0000)           # Sync Impulse Length
w16(0x06, 0x0000)           # PDI Drive Type
w16(0x08, SYNC_TYPE)        # [B] byte8: Sync Type
w16(0x0A, 0x0000)           # Reserved

# ---- 邮箱 SM0/SM1（V6: CoE 使能, 0x1000/0x80 收, 0x1080/0x80 发）[B] ----
w16(0x0C, 0x1000)           # Bootstrap SM0 addr
w16(0x0E, 0x0080)           # Bootstrap SM0 size
w16(0x10, 0x1080)           # Bootstrap SM1 addr
w16(0x12, 0x0080)           # Bootstrap SM1 size
w16(0x14, 0x1000)           # 常规 SM0 addr
w16(0x16, 0x0080)           # 常规 SM0 size
w16(0x18, 0x1080)           # 常规 SM1 addr
w16(0x1A, 0x0080)           # 常规 SM1 size

# ---- 过程数据 SM2/SM3（0x001C-0x0023）[B] 偏移按 ETG.1000.6 ----
w16(0x1C, SM2_ADDR)
w16(0x1E, SM2_SIZE)
w16(0x20, SM3_ADDR)
w16(0x22, SM3_SIZE)
w16(0x24, SM_TYPES[0] | (SM_TYPES[1] << 8))   # SM0/1 类型
w16(0x26, SM_TYPES[2] | (SM_TYPES[3] << 8))   # SM2/3 类型

# ---- 分类区（categories，起始 0x0040 [B]）：[类型2][长度2][数据...] ----
CAT_OFF = 0x40

# 身份分类 (type 10): VID+PID+Rev+Serial
ident = struct.pack("<IIII", VENDOR_ID, PRODUCT_CODE, REVISION, 0)
w16(CAT_OFF, 10)
w16(CAT_OFF + 2, len(ident))
img[CAT_OFF + 4: CAT_OFF + 4 + len(ident)] = ident
CAT_OFF += 4 + len(ident)

# 字符串分类 (type 11): 数量 + 若干 \0 结尾字符串（SOEM 从这里读设备名）
strs = DEV_NAME.encode()
blob = bytes([1]) + strs + b"\x00"
w16(CAT_OFF, 11)
w16(CAT_OFF + 2, len(blob))
img[CAT_OFF + 4: CAT_OFF + 4 + len(blob)] = blob
CAT_OFF += 4 + len(blob)

# 分类区结束符
w16(CAT_OFF, 0xFFFF)

import sys
out = sys.argv[1] if len(sys.argv) > 1 else OUT_DEFAULT
open(out, "wb").write(img)
print(f"SII written: {out} ({SIZE}B)")
print(f"  identity: VID=0x{VENDOR_ID:08X} PID=0x{PRODUCT_CODE:08X} name={DEV_NAME}")
print(f"  SM2 out: 0x{SM2_ADDR:04X}/{SM2_SIZE}  SM3 in: 0x{SM3_ADDR:04X}/{SM3_SIZE}")
print("  [B] 常量需 bring-up 核对（DOC/bringup.md）")
