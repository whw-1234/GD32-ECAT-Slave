# Bring-up 手册 —— 自研板到手后的上电与联调规程

> 适用硬件：GD32F407VET6 + LAN9252 从站板（SCH_Schematic1_2026-11-08.pdf）
> 固件：本仓库 V5+（bare 或 rtos 任一，hex 已就绪）
> ⚠ 所有标 [B] 的项（代码内注释/本文件）= 硬件实测待核对项

## 一、上电自检（无 EtherCAT，30 分钟）

1. **电源轨逐测**（不插网线）：TYPE-C 供电 → 测 5V/VOUT/3V3/LAN9252 各电源域
   （VDDIO 3.3V、VDDCR 1.2V、VDD33TXRX 3.3V、VDD12TX 1.2V——数值不对立即断电查板）。
2. **X11 (MCU 25MHz) / X10 (ESC 25MHz)** 起振：示波器看 OCS_IN/OCS_OUT 与 OSC_IN/OSCO。
3. SWD 连接（PA13/PA14）→ 下载 hex（project/ 的 .hex 已生成）。
4. **日志口**：USB 转 485 接板端子，115200-8-N-1，应看到：
   `fw banner / clk SYSCLK=168MHz / esc selfcheck OK: type=8813 ...`
   - `esc selfcheck FAIL: type=xxxx vid=...` → 记录实测值！**把实测值回写
     esc_regs.h 的 [B] 期望常量**（Type/Vendor 不符通常是手册值记错，不是故障）。
5. 按键 KEY1/KEY2 → 蜂鸣单响/双响；LED4(黄)=ESC RUN 灯状态。

## 二、SII 烧写与校准（EtherCAT 前置，第一关）

> ESC 上电时从 M24C16 加载配置；**EEPROM 为空 = ESC 不工作**。两条路径：

**路径 a（推荐，无 TwinCAT）：eepromtool 烧写 + 读回核对**
```
python tools/gen_sii.py                     # 生成 gd32_io_slave_sii.bin
cd D:\vs2025\EtherCAT_Master\SOEM\bin
slaveinfo \Device\NPF_{16F282B2-...}        # 先确认能枚举到"未知从站"（SII 空时 name 为空）
eepromtool \Device\NPF_{...} -i 1           # 读 EEPROM 信息
eepromtool \Device\NPF_{...} -w 1 ..\..\esi\gd32_io_slave_sii.bin
eepromtool \Device\NPF_{...} -i 1           # 读回，逐字对照 gen_sii.py 常量
```
读回不符 → 对照 **LAN9252 DS "EEPROM Data Layout" 表**修正 gen_sii.py 常量
（重点：PDI Control/PDI Type 字节、SM2/SM3 地址偏移、分类区起始偏移）→ 重生成重烧。

**路径 b（有 TwinCAT 时）**：导入 master/esi/GD32_ECAT_Slave.xml → 扫描设备 →
"Write EEPROM" 由 ESI 自动生成 SII 烧写——社区标准做法，作为路径 a 的交叉验证。

## 三、EtherCAT 链路联调

1. 网线：电脑有线网卡(Killer E2600) ↔ 板 J1(IN 口)。
2. `slaveinfo <ifname>`：应显示 `GD32ECAT`，VID=0x00000064 PID=0x00000001。
3. `simple_ng <ifname>`：进 OP 后改输出字节 bit0 → 蜂鸣器响；TxPDO 里按键/心跳可见。
4. `python master/scripts/regression.py`（V7 交付）：自动回归全项。

## 四、[B] 待核对项汇总（代码内同样标注）

| 项 | 当前值 | 核对方法 |
|---|---|---|
| ESC Type 寄存器 | 0x8813 | esc selfcheck 读回值 → 回写 esc_regs.h |
| Vendor ID | 0x0000064B | 同上 |
| SM2/SM3 缓冲地址 | 0x1100/0x1180 | SII 与 ESC SM 寄存器 0x0820/0x0828 对照 |
| SM 看门狗分频 | 100/10 (≈100ms) | 主站拔网线实测从站回 SafeOp 时间 |
| EXTI1 触发沿 | 下降沿（IRQ 低有效） | 示波器看 PA1 |
| SII 全部 [B] 常量 | 见 gen_sii.py | 路径 a 读回核对 |
| GD32 Flash 写兼容性 | STM32 HAL 流程 | param_commit 后断电重启验证参数保持 |

## 五、已知边界

- V5 为自由运行模式（5ms 轮询交换）；DC/SYNC0 对齐是 V6。
- 邮箱未启用（CoE 是 V6）——SII 邮箱区全 0，主站不会开邮箱。
- 首次进 OP 前必须完成第二节（SII），否则 ESC 状态机停在 INIT。
