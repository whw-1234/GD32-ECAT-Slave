# 验收与老化清单（硬件到手后逐条执行并记录日期/结果）

> 每条通过打 [x] 并注日期；失败项记原因与处理。全部通过 = V7 可交付。

## 1. 基础 bring-up（DOC/bringup.md 全规程）
- [ ] 电源轨全测（+5V/VOUT/3V3/LAN9252 四域）
- [ ] 双晶振起振（MCU 25M / ESC 25M）
- [ ] SWD 下载 + 日志口输出 banner
- [ ] esc selfcheck OK（实测 Type/Vendor 回写 esc_regs.h）

## 2. 参数与安全
- [ ] param_commit 后断电重启参数保持
- [ ] param_commit 写一半断电 → 重启回滚旧参数（seq 生效）
- [ ] 看门狗：裸机卡死模拟 → 3s 复位；RTOS 杀掉 TaskECat → 3s 复位
- [ ] 黑匣子：制造 3 类 FAULT → 断电重启 → bsp_blackbox_read 读全

## 3. EtherCAT 链路
- [ ] SII 烧写校准（路径 a，全部 [B] 常量核对回写）
- [ ] slaveinfo 显示 GD32ECAT / VID 0x64 / PID 1
- [ ] 进 OP，1kHz PDO 无丢周期（WcState 稳定）
- [ ] 蜂鸣边沿测试（regression.py [3]）
- [ ] 心跳 100 周期零异常（regression.py [4]）
- [ ] 停发 1s → 回 SafeOp，恢复后回 OP（regression.py [5]）
- [ ] SDO：读 0x1018 身份 / 写 0x2000 参数（越界 Abort）/ 0x2FFF 落盘
- [ ] DC：SYNC0 对齐抖动 < 1% 周期（示波器/DWT）

## 4. 本地外设
- [ ] 按键消抖（连按 20 次无误差）、长按事件
- [ ] 蜂鸣三种报警音区分
- [ ] OLED 状态页实时刷新且周期抖动不变
- [ ] CAN/RS485/USB（V4 E 层接口，按需验证）

## 5. 老化
- [ ] 72h 连续 OP 运行（双口级联），无看门狗复位
- [ ] 上电 100 次循环，全部自动进 OP
- [ ] 温度记录（如有热像/温度计）

## 6. 文档闭环
- [ ] bringup.md 中所有 [B] 项已实测回写代码
- [ ] ADR 债务清单已清（或明确转 V8）
- [ ] regression.py 全 PASS 截图/日志归档
