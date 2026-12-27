# -*- coding: utf-8 -*-
"""
fmt_allman.py — 括号风格统一（Allman）：控制语句/typedef 的 { 移到独立一行
规则:
  1. if/else if/else/for/while/switch 的 { 换行
  2. typedef struct/enum 的 { 换行
  3. 单行空函数体 f() { } -> 三行
  4. 初始化器（= { ... }）保持原样（含嵌套数组初始化）
  5. 行尾注释随 { 一起移到下一行
"""
import re
import sys
from pathlib import Path

def is_initializer(core: str) -> bool:
    return ('= {' in core) or ('={' in core)

def split_lone_comment(line: str):
    """已转换的 '    { /* 注释 */' -> 注释独立成行"""
    stripped = line.rstrip()
    m = re.match(r'^([ 	]*)\{\s*(/\*.*\*/)\s*$', stripped)
    if not m:
        return None
    return [m.group(1) + '{', m.group(1) + '    ' + m.group(2)]

def split_brace(line: str):
    """返回要插入的行列表 或 None(不处理)"""
    stripped = line.rstrip('\n').rstrip()
    indent = stripped[:len(stripped) - len(stripped.lstrip())]
    body = stripped.strip()

    # 先提取行尾注释再判 {（注释在 m.group(1)，{ 在 m.start() 位置，必须保留）
    comment = ''
    m = re.search(r'\{\s*(/\*.*\*/)\s*$', body)
    if m:
        comment = ' ' + m.group(1)
        body = body[:m.start() + 1].rstrip()

    if not body.endswith('{'):
        return None
    core = body[:-1].rstrip()

    classify = None
    if re.match(r'^typedef\s+(struct|enum)\b', core):
        classify = 'typedef'
    elif re.match(r'^\}\s*else\s+if\b', core):
        classify = 'else_if_after_brace'
    elif re.match(r'^\}\s*else\s*$', core):
        classify = 'else_after_brace'
    elif re.match(r'^else\s+if\b', core):
        classify = 'else_if'
    elif re.match(r'^else\s*$', core):
        classify = 'else'
    elif re.match(r'^(if|for|while|switch)\b', core):
        classify = 'control'
    elif is_initializer(core):
        return None
    elif re.match(r'^[A-Za-z_][\w \t\*]*\([^;{}]*\)$', core) and '(' in core:
        classify = 'function'
    else:
        return None

    brace_line = indent + '{' + comment
    if classify == 'else_if_after_brace':
        return [indent + '}', indent + core.lstrip('}').strip(), brace_line]
    if classify == 'else_after_brace':
        return [indent + '}', indent + 'else', brace_line]
    return [indent + core, brace_line]

def fmt_file(f: Path) -> int:
    lines = f.read_text(encoding='utf-8').splitlines()
    out = []
    changed = 0
    i = 0
    while i < len(lines):
        r = split_brace(lines[i]) or split_lone_comment(lines[i])
        if r is None:
            out.append(lines[i])
            i += 1
            continue
        out.extend(r)
        changed += 1
        i += 1
    if changed:
        f.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
    return changed

def main():
    roots = [Path(a) for a in sys.argv[1:]]
    total = 0
    for root in roots:
        for f in sorted(root.glob('**/*')):
            if f.suffix not in ('.c', '.h'):
                continue
            if 'FreeRTOS' in str(f.parent):      # 内核/第三方不动
                continue
            if f.name == 'stm32f4xx_hal_conf.h':
                continue
            total += fmt_file(f)
    print(f'转换 {total} 处')

if __name__ == '__main__':
    main()
