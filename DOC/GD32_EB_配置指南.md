# GD32 Embedded Builder 配置指南（CubeMX 式工作流）

> 版本：EB v1.5.11（D:\GD32_DevTools\06_Embedded_Builder\）
> 本项目的 EB 工程已生成并验证：`gd32/eb/ethercat_gd32_bare` 与 `ethercat_gd32_rtos`
> （bare 已完整构建出 elf/bin/hex；rtos 已构建成功，见第五节）

---

## 一、EB 的"CubeMX 等价物"是什么

| CubeMX 里的 | EB 里的对应物 | 说明 |
|---|---|---|
| 新建工程选芯片 | New Project 向导（选 GD32F407VE） | 生成 SPL 工程骨架 |
| Clock Configuration 时钟树 | **Clock Configurator 视图** | 图形化配置 PLL/分频，实时显示频率 |
| Pinout & Configuration 引脚图 | **Pinout View 视图** | 图形化看/改引脚复用 |
| Peripherals 外设参数 | **Peripheral Configurator 视图** | 外设参数图形化配置 |
| Middleware/固件包选择 | `gd32f4xx_libopt.h`（启用哪些 SPL 模块） | 文本式，注释/反注释即开关 |

**与 CubeMX 的关键差异（要如实知道）**：EB 的配置器偏"参数计算与核对"，生成的
初始化代码深度不如 CubeMX——本项目的策略是：**EB 建工程 + 配置器做核对，
外设初始化代码手写在 bsp/ 层**（已全部完成，这就是 V8 的内容）。配置器改参数
时，对照 bsp/ 里对应文件同步修改。

## 二、把本项目导入 EB（30 秒）

1. 双击 `GD32EmbeddedBuilder.exe` 启动，workspace 选 `D:\GD32_ECAT_Slave\gd32\eb\workspace`。
2. File → Open Projects from File System → Directory 选
   `D:\GD32_ECAT_Slave\gd32\eb\ethercat_gd32_bare` → Finish（两个工程同理导入）。
3. 左侧 Project Explorer 出现两个工程（Application/Bsp/Common/Peripherals/Startup
   虚拟分组 = 我们的四层结构）。
4. 右键工程 → Build Project。产物在工程下 `GD32F4XX/` 子目录
   （elf/bin/hex/map/lst）。

## 三、用配置器做"CubeMX 式配置"（以改时钟为例）

1. 打开工程后：Window → Show View → **Clock Configurator**（或工程右键里找
   GD32 视图）。
2. 时钟树视图里拖动/输入：HXTAL 25MHz → PLL 参数 → 看 CK_SYS 结果是否 168MHz。
3. **核对**：与 `gd32/bsp/bsp_clock.c` 里的 `rcu_pll_config(RCU_PLLSRC_HXTAL, 25, 336, 2, 7)`
   一致（视图改了参数就把代码同步改掉——单一事实来源在代码，视图是核对工具）。
4. Pinout View：对照 `bsp/board.h` 核对每个网络引脚；Peripheral Configurator：
   对照 bsp/ 各外设文件参数。

## 四、已踩过的 EB 坑（本机实录）

| 坑 | 处理 |
|---|---|
| SPL 官方 EB 模板的工具链相对路径是旧版布局（`Tools/ARMEmbeddedGCC/bin`），EB 1.5.11 实际目录是 `StdARMGCC15.2.1/bin` | 两个工程的 .cproject 已写死绝对路径（GCC + make 的 BuildTools） |
| headless/导入时工程被复制进 workspace，`../` 相对包含路径穿透链接失效 | .cproject 包含路径已全部绝对化（D:/GD32_ECAT_Slave/...） |
| headless 构建偶发 JVM 退出码 1（工作区锁） | 删 workspace/.metadata/.lock 重试；GUI 里无此问题 |
| SPL 模板默认 C90 | 已在工程里启用 C99/gnu11 |
| 命令行构建 | 见下节命令 |

## 五、命令行构建（不需要打开 GUI）

```bash
# 进入 EB 安装目录运行（工具链路径已写死在工程里，无需额外环境变量）
cd /d D:\GD32_DevTools\06_Embedded_Builder\GD32EB_v1.5.11_Rel\GD32EB

# 直接用工程生成的 makefile（EB 的 GCC + make）
cd D:\GD32_ECAT_Slave\gd32\eb\ethercat_gd32_rtos\GD32F4XX
make all -j8 PATH="/d/GD32_DevTools/06_Embedded_Builder/GD32EB_v1.5.11_Rel/GD32EB/plugins/com.gd.tools.stdarmgcc15.2.1_1.0.0.202604291646/Tools/StdARMGCC15.2.1/bin:/d/GD32_DevTools/06_Embedded_Builder/GD32EB_v1.5.11_Rel/GD32EB/plugins/com.gd.tools_1.0.2.202604021618/Tools/BuildTools/2.10-20180103-1919/bin:/usr/bin"
```

## 六、验证状态（2026-11-14）

| 工程 | 编译器 | 结果 | 产物 |
|---|---|---|---|
| ethercat_gd32_bare | EB GCC 15.2.1 | **0 错 0 警** | elf/bin/hex ✓ |
| ethercat_gd32_rtos | EB GCC 15.2.1 | **0 错 0 警** | elf/lst ✓ |
| ethercat_gd32_bare | Keil ARMCC 5.06 | 0 错 0 警 | hex ✓ |
| ethercat_gd32_rtos | Keil ARMCC 5.06 | 0 错 0 警 | hex ✓ |
