# APP V1 —— 应用骨架

## 相对 S1 的变化
- **APP 层去硬件化**：所有 app_*.c 不再包含任何芯片头文件（stm32f4xx_hal.h 等），
  对硬件的全部需求收敛到 `app_port.h` 一份接口清单里；驱动层未就位时用
  `port_stub.c` 桩顶上。**这一条是本版本最重要的结构决策。**
- 新增 `app_state`：应用状态机（INIT/RUN/FAULT），迁移表驱动。
- 调度器/按键/蜂鸣器/日志从 S1 重构进 APP 层，引脚相关代码全部移出。
- S1 的 `bsp_*`（时钟/串口）属于驱动层，保留不动；`main.c` 的接线示例见本目录 README 末尾。

## 阅读顺序
1. `app_port.h` —— 先看 APP 层"要什么"，这是理解整个分层的钥匙
2. `app_state.h/.c` —— 状态机怎么用"迁移表"表达（本版本核心）
3. `app_sched.h/.c` —— 函数指针任务表
4. `app_key.h/.c` —— 按键状态机（事件回调上抛）
5. `app_buzzer.h/.c` —— 模式表驱动
6. `app_log.h/.c` —— 日志前端
7. `port_stub.c` —— 桩实现（看懂 APP 是怎么被"喂"的）
8. `app_main.h/.c` —— 编排入口

## 行为定义（V1）
- 上电 → INIT：打印 banner、执行自检（V1 自检恒过）→ RUN（单响一声）
- KEY1 按下 → 单响；KEY2 按下 → 双响
- KEY1 长按 → 模拟故障 → FAULT 态（长鸣）；KEY2 长按 → 清故障 → RUN（V2 换成真实错误管理器）

## main() 接线示例（驱动层就位后）
```c
int main(void) {
    HAL_Init();
    bsp_clock_init();          /* 驱动层: 时钟 */
    bsp_uart_init();           /* 驱动层: 串口 */
    bsp_port_real_init();      /* 驱动层: 实现 app_port.h 的真实版 */
    app_main_init();           /* APP 层 */
    while (1) { app_main_poll(); }
}
```

## 自查记录
见文件末尾《V1 自查报告》。

## V1 自查报告（2026-11-12）

**1. 静态检查（tools/check_app.py）：0 问题**
- APP 层纯净性：所有 app_*.c/h 无任何 stm32/gd32/bsp 头文件 ✓
- 声明/实现一致、配对包含、括号配平 ✓
- 说明：检查脚本本身在编写过程中修了 3 个自身 bug（static 判定取行错误、
  __attribute__ 声明不识别、findall 返回元组），属脚本迭代，不影响源码结论。

**2. 状态机走查表（人工）**

| 当前态 | 事件 | 迁移 | 动作 | 结论 |
|---|---|---|---|---|
| INIT | SELFTEST_PASS | RUN | 单响 | ✓ |
| INIT | SELFTEST_FAIL | FAULT | 长鸣 | ✓ |
| RUN | FAULT_SET | FAULT | 长鸣 | ✓（KEY1 长按） |
| FAULT | FAULT_CLEAR | RUN | 单响 | ✓（KEY2 长按） |
| RUN | FAULT_CLEAR | — | 警告日志 | ✓ 非法迁移不静默 |
| 任意 | 事件组合未列出 | — | 警告日志 | ✓ |

**3. 走查发现并修正的问题**
- 初始化顺序：原版先发 SELFTEST_PASS 再 init 蜂鸣器，开机提示音时蜂鸣器未就绪
  （虽不崩溃，但语义错误）→ 已改为业务模块先就位、最后发状态机事件。
- 按键数量硬编码 2u → 抽成 `APP_KEY_NUM`。

**4. 已知约束（留给 V2+）**
- `KEY_LONG_MS` 必须是采样周期(10ms)整数倍，否则长按事件不触发（== 精确命中设计）。
- port_time_ms 桩"每次调用+1ms"，真实驱动层就位后行为才真实。
