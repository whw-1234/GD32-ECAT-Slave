# GD32 EtherCAT 从站固件 —— 分阶段构建项目

> **★ 第一次进这个目录？按顺序读三份文档：**
> 1. [`00_START_HERE_项目逻辑与方法论.md`](00_START_HERE_项目逻辑与方法论.md) —— 项目是什么、为什么这么实现、新项目七步法、三张脑图
> 2. [`VERSIONS.md`](VERSIONS.md) —— **版本总索引（权威）**：现有几个版本、血缘关系、命名规范、目录树
> 3. 各版本文件夹内的 README —— 该版阅读顺序与自查报告
>
> **双版本说明**：主线是**裸机**（V1→V2→V3，协作调度）；`rtos_v3_freertos/` 是
> 功能等价的 FreeRTOS 平行版（内核源码已含），取舍、并发设计矩阵、Keil 移植
> 步骤见其 README。早期 stage1_foundation 已归档至 `archive/`。

> 硬件：`GD32F407VET6 + LAN9252`（从站板，原理图 SCH_Schematic1_2026-11-08.pdf）
> 代码按 STM32F407VET6 + HAL 库编写（与 GD32F407 引脚/外设兼容），Keil MDK 工程
> 在 `E:\32cubemx project\ethercat_init`。开发阶段直接用现有工程编译，烧到 GD32 上跑。

## 一、功能进度轴（V1~V7，文件夹命名以此为准；详见 VERSIONS.md）

| 版本 | 裸机 | RTOS | 内容 | 关键学习点 |
|---|---|---|---|---|
| V1 | `app_v1_skeleton` ✅ | — | 应用骨架：port接口+状态机+调度器+按键+蜂鸣器+日志 | 分层、表驱动、时间片轮询 |
| V2 | `app_v2_params_faults` ✅ | — | 参数表(双区+CRC回滚) + 错误码管理器 | 掉电安全、故障分级 |
| V3 | `app_v3_ecat_image` ✅ | `rtos_v3_freertos` ✅ | 过程映像 + EtherCAT周期任务 + 安全输出态 + 心跳 | 过程数据、并发保护 |
| V4 | 计划·两版共用 | 计划·两版共用 | 驱动层(bsp_port 真实现) | 外设初始化套路、port落地 |
| V5 | 计划 | 计划 | ESC 驱动 + 最小 EtherCAT 从站 | SPI PDI、AL状态机、PDO |
| V6 | 计划 | 计划 | CoE 邮箱(SDO/对象字典) + DC 分布式时钟 | 邮箱协议、DC 同步 |
| V7 | 计划 | 计划 | 整合：OLED/TF/黑匣子/联调 | 工业级从站全貌 |

每个版本的 README.md 是该版本的"阅读地图"；早期 stage1_foundation 已归档至 `archive/`（其 BSP 部分仍是 V4 素材）。

## 二、架构决策（为什么这么设计——这是项目级思考，不是完成任务）

| 决策 | 理由 |
|---|---|
| 不用 RTOS，协作调度 + 中断驱动 | 从站周期任务由 ESC 的 IRQ 触发（实时性来自硬件中断，不来自 RTOS 抢占）；任务本身是顺序的（读事件→交换PDO→应用逻辑），协作调度完全够，且省掉优先级/栈一类的心智负担。V7 若需要，OLED/日志放后台，也不需要 RTOS（rtos_v3 已给出对照答案）。 |
| EtherCAT 协议栈自写最小版 | 1) SSC 需 ETG 会员资格，且有固定框架约束，代码可读性差；2) IO 从站的最小协议栈（AL 状态机 + SM 看门狗 + PDO）规模可控、每一行都读得懂，符合"深入理解"的目标；3) V5 的 esc_hw 层是干净接缝——将来要换 SSC（商业产品时），只替换 V5 的协议栈层，V1/V2/V3/V4/V7 全部复用。 |
| 表驱动（错误码表/参数表/过程映像表/任务表） | 四张表是四个"单一事实来源"：固件行为、ESI 文件、上位机诊断都从表派生，杜绝多处不一致。函数指针表让新增功能=加一行表项，不改主干逻辑。 |
| 引脚全部集中在 board.h | 原理图任何改动只改一个文件；引脚名与原理图网络一一对应，读代码=读原理图。 |
| 注释策略 | 每个文件头部一段"要点"注释（为什么/是什么），代码内部只在非显然处留一行；不写废话注释。 |

## 三、怎么把某个版本跑起来（Keil）

1. 把版本文件夹里的 `.c/.h` 拷进 `E:\32cubemx project\ethercat_init`（裸机版的
   `main.c/stm32f4xx_it.c/stm32f4xx_hal_conf.h` 覆盖 Core 下同名文件，其余文件放
   Core 同级新建的 `Bsp/`、`App/` 文件夹；RTOS 版另见其 README 第三节移植步骤）。
2. Keil 里：新建分组 `Bsp`、`App`，把对应 `.c` 拖进去；`Options → C/C++ → Include Paths` 加上 `Bsp` 和 `App` 目录。
3. 编译 → ST-Link 下载 → 用 USB 转 485 接板上 RS485 端子（115200-8-N-1）看日志。
4. 该版本 README 末尾有"预期现象/自查报告"，逐条对着做。

## 四、环境现状（2026-11-13）

- 编译工具链：Keil MDK V5.24a（E:\Keil）+ VS2026 备用
- 主站联调：`D:\vs2025\EtherCAT_Master\SOEM\bin\`（slaveinfo / eepromtool / simple_ng）+ pysoem
- 从站硬件未到手；V1~V3 可在"无板"状态下读（桩环境），V5 起需要板子联调

## 五、当前进度

- [x] BSP 素材（时钟/串口/HAL配置/中断）—— 已归档 `archive/stage1_foundation`，V4 复用
- [x] **裸机 V1~V3**（骨架 → 参数+故障 → 过程数据应用），每版自带自查报告
- [x] **RTOS V3 平行版**（4 任务架构、并发矩阵、移植步骤）
- [x] 方法论文档 00_START_HERE + 版本总索引 VERSIONS.md + 自查工具 tools/
- [ ] **V4 驱动层**（bsp_port 真实现，替换两版的 port_stub）—— 下一步
- [ ] V5 ESC驱动+最小从站 → V6 CoE/DC → V7 整合
