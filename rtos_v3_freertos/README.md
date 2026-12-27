# RTOS V3 —— FreeRTOS 平行版本（与裸机 app_v3 功能等价）

> **回答：原版本是裸机**（无操作系统，协作调度器轮询任务表）。
> 本目录是它的 RTOS 对照副本：同样的业务（状态机/参数/错误/过程映像），
> 换成 FreeRTOS 任务架构。内核源码已含在 `FreeRTOS/`（31 文件，
> 从 FreeRTOS-Kernel 官方仓库裁剪：核心 + RVDS/ARM_CM4F 移植层 + heap_4）。

## 一、裸机 vs RTOS：到底差在哪（决策依据）

| 维度 | 裸机(协作调度) | RTOS(本版本) |
|---|---|---|
| 任务切换 | 主动：任务跑完回 poll | 内核抢占：高优任务就绪立即切 |
| 实时性来源 | 中断 + 非阻塞纪律 | 中断 + 优先级 |
| 蜂鸣器节拍 | 10ms 任务轮询走表 | 任务阻塞 DelayUntil，空闲零 CPU |
| 共享数据 | 天然安全（单上下文顺序执行） | **必须显式设计**：队列/互斥/临界区 |
| 栈开销 | 一份主栈 | 每任务独立栈 + 内核(约 6~10KB) |
| 最坏延迟 | 任务互相拖延（日志最长拖 9ms） | 由优先级决定，可预测 |
| 出错方式 | 卡死某任务=全停 | 优先级反转/竞态/栈溢出（有钩子抓） |
| 调试难度 | 低（顺序执行） | 中（需任务视角） |
| 何时选 | 任务少、逻辑顺序、无阻塞操作 | 有阻塞 IO、周期抖动要求严格、模块多 |

**本项目两个版本都能胜任**——功能完全一致。留双版本的价值：
1. 对照着读，你会真正理解 RTOS 解决的是"什么问题"（共享数据、阻塞、延迟可预测性），
   而不是"显得专业"。
2. 将来从站业务变复杂（CoE 邮箱解析、OLED 大块刷新、文件系统），裸机的
   "非阻塞纪律"会越来越难维持——那时切 RTOS 版是水到渠成，而不是推倒重来。

## 二、RTOS 任务架构

```
                       ┌────────────────────────────┐
 ESC IRQ(S4起) ──────> │ TaskECat (prio4, 512W)     │ 5ms/IRQ 驱动
   app_ecat_kick_from_isr│ 读输出→apply→collect→写回 │ 任务通知唤醒
                       └──────┬─────────────────────┘
                              │ 蜂鸣请求(队列)
 按键事件(队列) ┌─────────────┴───────────────┐   ┌──────────────────┐
 ┌───────────> │ TaskApp (prio3, 512W)       │──>│ TaskBuzz(prio1)  │
 │TaskKey(2,256)│ 状态机/错误/参数(唯一写者)  │   │ 收请求→模式表节拍 │
 │10ms采样+消抖 └─────────────────────────────┘   │ DelayUntil 阻塞   │
 └───────────────────────────────────────────────┴───┴──────────────────┘
 共享设施: 日志互斥量(所有任务) / 过程映像快照临界区(TaskECat 读)
```

### 任务表（唯一登记处：`app_rtos_main.c`）

| 任务 | 优先级 | 栈(words) | 触发方式 | 职责 |
|---|---|---|---|---|
| TaskECat | 4 | 512 | 5ms 轮询(桩期)/任务通知(S4) | EtherCAT 周期全链路 |
| TaskApp | 3 | 512 | 按键事件队列(阻塞) | 状态机/错误/参数决策（唯一写者） |
| TaskKey | 2 | 256 | vTaskDelayUntil 10ms | 按键采样+消抖+事件入队+电平快照 |
| TaskBuzz | 1 | 256 | 蜂鸣请求队列(阻塞) | 模式表节拍执行（硬件独占） |

### 并发保护矩阵（本版本的核心教学页）

| 共享资源 | 写者 | 读者 | 保护方式 | 为什么 |
|---|---|---|---|---|
| 按键电平快照(1B) | TaskKey | TaskECat | 无锁 | 单字节对齐读写 Cortex-M 原生原子 |
| 状态+错误位图+按键(3B) | TaskApp | TaskECat | 临界区(极短) | 三字段要"同拍快照"，单字节原子不够 |
| 蜂鸣模式请求 | TaskApp+TaskECat | TaskBuzz | 队列 | 跨任务传数据的标准答案 |
| 按键事件 | TaskKey | TaskApp | 队列 | 同上 |
| 日志口 | 所有任务 | — | 互斥量 | 输出可能"慢"(阻塞IO)，需防行交错 |
| 参数区 | TaskApp 专属 | — | 无需 | 所有权唯一，别人不碰 |
| ESC 数据缓冲 | (S4)IRQ驱动 TaskECat | — | 任务通知 | ISR→任务最高效通道 |

**三条并发铁律**（代码里处处体现）：
1. **所有权优先于锁**：一个数据一个写者，就没有竞态。
2. **传数据用队列，不共享缓冲**：队列 = 线程安全的搬运工。
3. **互斥量给可能阻塞的操作，临界区给"快照"**：临界区内绝不能阻塞。

## 三、FreeRTOS 移植步骤（Keil MDK，正式接硬件时照做）

1. **加源码组**：Keil 新建组 `FreeRTOS`，加入：
   `FreeRTOS/tasks.c queue.c list.c event_groups.c stream_buffer.c timers.c`
   `FreeRTOS/portable/RVDS/ARM_CM4F/port.c`
   `FreeRTOS/portable/MemMang/heap_4.c`
2. **Include Paths** 加：`FreeRTOS`、`FreeRTOS/include`、
   `FreeRTOS/portable/RVDS/ARM_CM4F`（portmacro.h 所在目录）。
3. **改 stm32f4xx_it.c**（RTOS 接管三个系统异常）：
   ```c
   void SVC_Handler(void)      { vPortSVCHandler(); }
   void PendSV_Handler(void)   { xPortPendSVHandler(); }
   void SysTick_Handler(void)  { xPortSysTickHandler(); }
   ```
4. **HAL 时间基迁走**：SysTick 已归 FreeRTOS，HAL_GetTick 改用 TIM7：
   - `HAL_InitTick()` 重写：配 TIM7 1ms 中断，NVIC 优先级 > 5
   - `TIM7_IRQHandler` 里调 `HAL_TIM_PeriodElapsedCallback` → `HAL_IncTick()`
   - （不迁的后果：HAL 超时函数全乱——这是 RTOS+HAL 最经典坑）
5. **中断优先级纪律**：凡调用 `FromISR` API 的中断，抢占优先级数值必须
   **≥ 5**（即优先级低于 configMAX_SYSCALL_INTERRUPT_PRIORITY）。
6. **验证三步**：
   - 跑起来后 `uxTaskGetStackHighWaterMark` 查每任务栈余量（留 25% 裕量）
   - 故意制造 malloc 失败/栈溢出 → 确认钩子抓到（日志+停机）
   - `vTaskList` 类调试口（configUSE_TRACE_FACILITY 开后可用）看任务状态

## 四、S4 接缝（与裸机版同样的接口承诺）

- `RTOS_ECAT_IRQ_MODE` 改 1（app_ecat.c 顶部）
- ESC IRQ 的 EXTI 服务程序里调 `app_ecat_kick_from_isr()`
- `port_stub.c` 的 ecat 四接口删除，由 bsp_port 真实实现
- TaskECat 从"5ms 自转"变"等铃干活"，周期对齐 ESC 事件

## 五、阅读顺序

1. 本 README（并发矩阵必须先看）
2. `app_rtos.h/.c` —— 队列/互斥量登记处 + 三个钩子
3. `app_rtos_main.c/.h` —— 任务表（对照任务表读下面每个任务）
4. `app_key.c` —— 任务体 + 队列发送 + 电平快照（裸机版同文件对照读）
5. `app_buzzer.c` —— 阻塞等请求 + DelayUntil 节拍（对比裸机轮询节拍）
6. `app_ecat.c` —— 双触发模式 + 任务通知
7. `app_main.c` —— TaskApp 所有权原则
8. `app_pimg.c` —— 临界区快照
9. `app_log.c` —— 互斥量 + 调度器未启动保护
10. `FreeRTOSConfig.h` —— 每项配置为什么这么设

## 六、自查报告（2026-11-12）

**1. 静态检查（tools/check_app.py）：0 问题**
（修复过程：初版漏实现 `Error_Handler`/`app_buzzer_init`，自查抓到后补齐）

**2. 并发走查表（人工）**

| 场景 | 期望行为 | 结论 |
|---|---|---|
| TaskKey 与 TaskApp 并发打日志 | 互斥量保证一行不拆开 | ✓ |
| 调度器启动前的 init 日志 | 无锁直发（互斥量不可用于无调度态） | ✓ |
| TaskECat 快照状态+错误+按键 | 临界区三字段同拍 | ✓ |
| 蜂鸣请求风暴（主站连续置 REQ） | 队列 4 深，满则丢弃（无害提示音） | ✓ |
| stop 后残留请求复响 | 已修复：xQueueReset 清队列再静音 | ✓ |
| TaskApp 阻塞等队列 | 事件驱动，无事件零 CPU | ✓ |
| 按键长按事件在 RTOS 版 | `>=`+单次标志（继承 V2 修复） | ✓ |
| 内核对象先于使用者 | objects_init 在建任务前 | ✓ |
| 栈溢出/断言/malloc 失败 | 三钩子全部日志+停机 | ✓ |

**3. 已知约束**
- port_stub 的时间桩(+1ms/次)在 RTOS 下意味着 TaskKey 的 10ms 实际是
  "10 次调用"——逻辑走查有效，时序验证必须等驱动层。
- FreeRTOSConfig.h 的堆 48KB 是估算初值，正式版用栈水位实测后收紧。
