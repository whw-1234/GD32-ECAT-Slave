# -*- coding: utf-8 -*-
"""
check_app.py — 分层固件静态自查（V4 起，支持多目录联合检查）
检查项:
  1. 纯净性: common/ 全部文件 + bare|rtos 的 app_*.c/h 禁止 include
     芯片/驱动头文件 (stm32|gd32|bsp_|FreeRTOS)；架构胶水(sys_glue/main/it/
     app_rtos*/hal_timebase/port_stub)豁免
  2. 声明 vs 实现: 所有 .h 声明的非 static 函数必须被实现
  3. 实现 vs 声明: 非 static 实现必须有声明（main/FreeRTOS 契约钩子豁免）
  4. 配对包含: app_x.c 须 include 自己的 app_x.h
  5. 括号配平
用法: python check_app.py common bare bsp        （裸机集）
      python check_app.py common rtos bsp FreeRTOS（RTOS 集）
"""
import re
import sys
from pathlib import Path

STYLE_CTRL = re.compile(r'(if|for|while|switch|else)[^;{}]*\{\s*$')
STYLE_ELSE = re.compile(r'^\s*\}\s*else.*\{\s*$')
BANNED_FULL  = re.compile(r'#include\s+"(stm32|gd32|bsp_|FreeRTOS)')  # common: 平台无关
BANNED_CHIP  = re.compile(r'#include\s+"(stm32|gd32|bsp_)')            # bare/rtos: 可用 FreeRTOS
# V4 起四接口由 common/port_ecat_stub.c 占位实现（V5 换 esc_hw 真实现）
EXPECTED_UNIMPL = set()
KEYWORDS = {'if', 'for', 'while', 'switch', 'return', 'else', 'do', 'sizeof'}
HOOKS = {'main', 'Error_Handler', 'HAL_RCC_CSSCallback', 'SystemInit',
         'SystemCoreClockUpdate', 'SystemInit_ExtMemCtl', 'assert_failed',
         'vApplicationMallocFailedHook', 'vApplicationStackOverflowHook',
         'vAssertCalled'}
GLUE = {'sys_glue.c', 'main.c', 'stm32f4xx_it.c', 'port_stub.c',
        'app_rtos.c', 'app_rtos_main.c', 'hal_timebase.c',
        'app_wdg.c', 'app_wdg.h'}   # 架构基础设施(看门狗策略与调度强相关)

DEFN = re.compile(r'^[A-Za-z_][A-Za-z0-9_ \*]*?([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{]*\)\s*\{', re.M)
DECL = re.compile(r'^\s*([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{]*?)\)\s*(?:__attribute__\s*\(\([^;]*?\)\)\s*)?;', re.M)

def strip_typedef_pp(text: str) -> str:
    keep = [l for l in text.splitlines()
            if not l.lstrip().startswith(('typedef', '#'))]
    return '\n'.join(keep)

def purity_level(f: Path):
    """返回 'full' / 'chip' / None（None=不检查纯净性）"""
    if f.parent.name == 'common' and f.suffix in ('.c', '.h') and f.name != 'port_stub.c':
        return 'full'
    if f.parent.name in ('bare', 'rtos') and f.name.startswith('app_') and f.name not in GLUE:
        return 'chip'
    return None

def check(folders: list):
    issues = []
    cs, hs = [], []
    for folder in folders:
        cs += sorted(folder.glob('**/*.c'))
        hs += sorted(folder.glob('**/*.h'))

    defined, declared = set(), set()

    for f in cs + hs:
        text = f.read_text(encoding='utf-8', errors='replace')
        # 1. 纯净性（分层规则见 is_pure_required）
        # 6. 括号风格（Allman：控制语句的 { 独立成行；初始化器 = { 豁免）
        if f.suffix == '.c' or (f.suffix == '.h' and 'FreeRTOS' not in str(f.parent)):
            for ln, raw in enumerate(text.splitlines(), 1):
                if '= {' in raw or '={' in raw:
                    continue
                if STYLE_CTRL.search(raw) or STYLE_ELSE.search(raw):
                    issues.append(f'{f.parent.name}/{f.name}:{ln}: 括号未独立成行(Allman)')
        lvl = purity_level(f)
        if lvl is not None:
            rx = BANNED_FULL if lvl == 'full' else BANNED_CHIP
            if rx.search(text):
                issues.append(f'{f.parent.name}/{f.name}: include 了下层头文件 {rx.search(text).group(0)}')
        # 5. 括号配平（FreeRTOS 内核头大量条件宏，不做配平检查）
        if 'FreeRTOS' not in str(f.parent) and text.count('{') != text.count('}'):
            issues.append(f'{f.parent.name}/{f.name}: 花括号不配平')
        if f.suffix == '.c':
            defined |= set(DEFN.findall(text))
            # 4. 配对包含（同名 .h 在任一目录即可）
            m = f.stem + '.h'
            if (f.name.startswith('app_') and m != 'app_port.h'
                    and f'#include "{m}"' not in text
                    and any(h.name == m for h in hs)):
                issues.append(f'{f.parent.name}/{f.name}: 未包含自己的头文件 {m}')

    for f in hs:
        if 'FreeRTOS' in str(f.parent) or f.name == 'stm32f4xx_hal_conf.h':
            continue
        text = strip_typedef_pp(f.read_text(encoding='utf-8', errors='replace'))
        for groups in DECL.findall(text):
            name = groups[1]
            if not name.startswith('_'):
                declared.add(name)

    for name in sorted(declared):
        if name not in defined and name not in EXPECTED_UNIMPL:
            issues.append(f'声明了 {name}() 但没有实现')

    impl_public = set()
    for f in cs:
        if 'FreeRTOS' in str(f.parent) or f.name in GLUE:
            continue
        text = f.read_text(encoding='utf-8', errors='replace')
        for m in DEFN.finditer(text):
            if 'static' not in m.group(0) and m.group(1) not in KEYWORDS:
                impl_public.add(m.group(1))
    for name in sorted(impl_public):
        if (name not in declared and name not in HOOKS
                and not name.endswith('_Handler') and not name.endswith('_IRQHandler')
                and not name.startswith('HAL_')):
            issues.append(f'实现了 {name}() 但没在任何 .h 声明')

    return issues

if __name__ == '__main__':
    folders = [Path(a) for a in sys.argv[1:]]
    issues = check(folders)
    print(f'== {" + ".join(f.name for f in folders)}: {len(issues)} 个问题 ==')
    for i in issues:
        print('  -', i)
    sys.exit(1 if issues else 0)
