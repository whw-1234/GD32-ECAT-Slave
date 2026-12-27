# APP V2 —— 参数存储 + 错误码管理

## 相对 V1 的变化
1. **`app_param`（新）**：参数表驱动（ID/默认值/上下限），get/set/commit；
   存储为"版本号+CRC16+双区交替"，掉电写一半自动回滚到另一区。
2. **`app_error`（新）**：错误码表（名称/严重级/报警样式/是否需确认）；
   FAULT 级错误 → 驱动应用状态机进 FAULT；恢复需显式确认（KEY2 长按）。
3. **`app_port` 扩展**：参数区读写接口（port_param_read_slot/write_slot），
   双区策略在 APP 层实现——驱动层只需要提供"一个槽的读写"。
4. **按键参数化**：消抖时长/长按时长改为可配置参数（原来写死）。
5. **自检接入错误管理**：V1 恒过 → V2 检查参数区完整性，损坏报
   ERR_PARAM_CORRUPT 并自动用默认值恢复运行。

## 阅读顺序
1. `app_param.h/.c` —— 参数表 + 序列化格式（版本+CRC+数据）
2. `app_error.h/.c` —— 错误码表驱动
3. `app_port.h` / `port_stub.c` —— 看新增的两个接口和桩实现
4. `app_main.c` —— 编排变化（param 最先、错误管理次之、自检变化）
5. `app_key.c` —— 参数如何被业务消费（param_get）

## 行为定义（V2）
- 上电 → 加载参数（坏区自动回滚/默认值）→ 自检（含参数完整性）→ RUN
- 参数损坏：报 ERR_PARAM_CORRUPT（WARN 级，不进 FAULT，用默认值继续跑）
- KEY1 长按 → error_raise(ERR_DEMO_FAULT)（FAULT 级）→ 状态机进 FAULT 长鸣
- KEY2 长按 → error_clear_all：还有未清的 FAULT 级错误则保持 FAULT 态，
  全部清完才回 RUN——**确认语义，不是无脑清零**

## 自查记录
见文件末尾《V2 自查报告》。

## V2 自查报告（2026-11-12）

**1. 静态检查（tools/check_app.py）：0 问题**

**2. 场景走查表（人工）**

| 场景 | 期望行为 | 结论 |
|---|---|---|
| 首次上电（两槽全空） | 版本不符→双槽无效→默认值+s_corrupt | ✓ |
| 自检发现 s_corrupt | raise ERR_PARAM_CORRUPT(WARN)，不进 FAULT，继续 RUN | ✓ |
| commit 正常路径 | 写槽0→回读CRC通过→下次翻转写槽1 | ✓ |
| commit 写坏一槽 | 回读校验失败→自动换槽写 | ✓ |
| 单槽 CRC 损坏后重启 | 自动回滚到另一槽 | ✓ |
| KEY1 长按 | raise DEMO_FAULT(FAULT级)→进 FAULT 长鸣；重复长按只记 DEBUG | ✓ |
| KEY2 长按(FAULT中) | 清全部→回 RUN 单响 | ✓ |
| KEY2 长按(RUN中) | 无 FAULT 级错误→不发迁移事件（无非法迁移告警） | ✓ |
| param_set 越界 | 拒绝并返回 false | ✓ |
| 加载数据超范围(手改/版本升级) | 该项回默认值并标记 corrupt | ✓ |

**3. 走查发现并修正的问题**
- **长按 == 缺陷**：V1 用 `held == KEY_LONG_MS` 精确命中，调度抖动 1ms 就
  永远丢事件 → V2 改为 `>= 阈值 + long_fired 单次标志`，并同步更新注释。

**4. 设计澄清**
- `error_clear_all` 的"清除≠修复"语义：故障源仍在时业务会立刻重新 raise，
  这是自愈式设计，不是缺陷。
- 双区交替策略：commit 只写一个槽（翻转），保证任何时刻至少有一个好槽。
