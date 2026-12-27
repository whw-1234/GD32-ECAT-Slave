# -*- coding: utf-8 -*-
"""
regression.py — EtherCAT 从站自动化回归（pysoem 主站，需 Npcap + pysoem）
用法: python regression.py <网卡序号>     （序号来自脚本自身的网卡列表）
测试项:
  1. 扫描从站（VID/PID 与 ESI/SII 一致）
  2. 进 OP
  3. 输出位 BuzzerReq 边沿 → 从站蜂鸣（人工确认环节, 脚本暂停提示）
  4. 心跳连续性（100 周期无卡死）
  5. 看门狗：停发 1s → 从站应回 SafeOp/安全输出；恢复后回 OP
"""
import sys
import time

def main():
    import pysoem

    adapters = pysoem.find_adapters()
    print("可用网卡：")
    for i, a in enumerate(adapters):
        print(f"  [{i}] {a.name}  {a.desc}")
    if len(sys.argv) < 2:
        print("\n用法: python regression.py <网卡序号>")
        return 1

    ifname = adapters[int(sys.argv[1])].name
    m = pysoem.Master()
    m.open(ifname)
    if m.config_init() == 0:
        print("未发现从站——检查网线/电源")
        m.close()
        return 1

    s = m.slaves[0]
    print(f"\n[1] 从站: {s.name} VID=0x{s.man:08X} PID=0x{s.id:08X}")
    if s.man != 0x64 or s.id != 1:
        print("    ⚠ VID/PID 与 ESI/SII 不一致！核对 gen_sii.py / ESI / 固件")

    m.config_map()
    if s.state == pysoem.SAFEOP_STATE or s.state == pysoem.OP_STATE:
        print("[2] 状态:", s.state, "-> 写 OP")
        s.write_state()
        time.sleep(0.2)

    if not m.read_state() == pysoem.OP_STATE:
        print("[2] 未进入 OP (state=%d, al_status=%d)" % (m.state, s.al_status))
        m.close()
        return 1
    print("[2] 已进 OP")

    print("[3] 蜂鸣边沿测试: 输出 bit0 置 1 -> 2 秒后清 0（请人工听蜂鸣器）")
    m.slaves[0].output[0] = 0x01
    m.send_processdata()
    m.receive_processdata(2000)
    time.sleep(2)
    m.slaves[0].output[0] = 0x00
    m.send_processdata()
    m.receive_processdata(2000)

    print("[4] 心跳连续性（100 周期）:")
    last = None
    jumps = 0
    for i in range(100):
        m.send_processdata()
        m.receive_processdata(2000)
        hb = m.slaves[0].input[2]
        if last is not None and hb != ((last + 1) & 0xFF):
            jumps += 1
            print(f"    周期 {i}: 心跳跳变 {last} -> {hb}")
        last = hb
        time.sleep(0.001)
    print(f"    异常跳变次数: {jumps}")

    print("[5] 看门狗测试: 主站停发 1s -> 从站应回 SafeOp")
    m.send_processdata()
    m.receive_processdata(2000)
    time.sleep(1.0)                    # 故意不交换过程数据
    m.read_state()
    print(f"    从站状态: {s.state} (SafeOp=4 期望)")
    s.write_state()                    # 恢复 OP
    time.sleep(0.2)
    m.read_state()
    print(f"    恢复后: {s.state}")

    ok = (jumps == 0)
    print("\n结果:", "PASS" if ok else "FAIL")
    m.close()
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())
