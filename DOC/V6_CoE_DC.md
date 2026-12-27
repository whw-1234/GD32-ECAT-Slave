# V6 里程碑 · CoE 邮箱 + 对象字典 + DC 同步

## 新增

| 文件 | 内容 |
|---|---|
| `common/ecat_od.c/h` | 表驱动对象字典：0x1000/0x1009/0x100A 立即数、0x1018 身份(读钩子)、0x6000 动态状态(按键/应用状态)、0x7000 蜂鸣命令(写钩子)、**0x2000 段映射参数表**(SDO 写=param_set 带范围检查)、0x2FFF commit 命令 |
| `common/ecat_mb.c/h` | 邮箱协议：SM0 收→CoE 解析→OD→SM1 发；SDO 快速传输(≤4B)；SDO Abort 应答；AU 交替位首版只告警([B]) |
| `ecat_slv.c` 增量 | SM0/SM1 事件接入、SM0 地址/长度动态读取、DC SYNC0 寄存器配置(ecat_slv_dc_init)、AL 事件掩码扩到 SM0..3 |
| `it.c`(两版) | EXTI3(PD3=SYNC0) → 周期任务对齐 DC 同步事件 |
| `gen_sii.py` | 邮箱 SM0/1 使能(0x1000/0x80, 0x1080/0x80)、SM 类型 01/02、SyncType=0x02(DC) |
| ESI XML | Sm0/Sm1 + Mailbox/CoE + Dc/Sync0(1ms) |

## 设计要点

1. **OD 与参数表单一数据源**：0x2000+i 直接调 param_get/set——主站改参与本地改参走同一份数据与同一套范围检查；0x2FFF 写非 0 = param_commit（落盘显式化）。
2. **SDO 快速传输为限**：本 OD 数据全 ≤4B 天然满足；分段传输等字符串对象需求出现再加（ADR 登记的推迟项）。
3. **DC 周期对齐**：ESC SYNC0(1ms, 寄存器直配 [B]) → EXTI3 → 周期任务；裸机抖动受主循环延迟上界约束，RTOS 版由任务通知直达。
4. 邮箱头位域按 ETG.1000.5（addr10|ch4|type2），实现过程中修正过一版错误编码（见 git 历史/自查记录）。

## 走查

| 场景 | 期望 | 结论 |
|---|---|---|
| SDO 读 0x1018:01 | 返回 VID 0x64 | ✓ |
| SDO 写 0x2000:0 超范围 | Abort 0x06090030 | ✓ |
| SDO 写 0x7000:01 =1 | 蜂鸣一声 | ✓ |
| SDO 写 0x2FFF | param_commit 落盘 | ✓ |
| 主站邮箱坏长度/坏通道 | 告警丢弃，不响应 | ✓ |
| SYNC0 到来 | 周期任务执行（bare kick / rtos notify） | ✓ |

## 硬件待办（并入 bringup.md）

AU 交替位实测收紧、SYNC0 边沿/极性确认、DC Cycle 寄存器单位核对（ns [B]）、SDO 用 TwinCAT/主站实测。
