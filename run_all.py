#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""run_all.py —— 一键编译 + 跑测试。

用法：
    python run_all.py                # 编译全部算法并跑全部测试
    python run_all.py --list         # 只列出算法与测试数量
    python run_all.py --algo dijkstra            # 只跑名字包含 dijkstra 的算法
    python run_all.py --chapter ch06             # 只跑某个章节目录
    python run_all.py --build        # 只编译，不测试
    python run_all.py -v             # 失败时把输入/输出/期望都打出来

约定（助教 agent 只需要知道这三条）：
    * 每个算法是 algo/**/*.cpp，算法名 = 相对 algo/ 的路径去掉 .cpp
      例如 algo/ch06_weighted/dijkstra.cpp  ->  ch06_weighted/dijkstra
    * 测试数据在 tests/<算法名>/NN.in 与 NN.out
      如果同目录有 check.py，则用 check.py <输入> <程序输出> <期望输出> 判定
      （check.py 退出码 0 表示通过），适合"答案不唯一"的题。
    * 退出码：0 = 全部通过；1 = 有失败。

只依赖 Python 3 标准库和 g++（可用 CXX 环境变量指定编译器）。
"""
import argparse
import os
import shutil
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.abspath(__file__))
ALGO_DIR = os.path.join(ROOT, "algo")
TEST_DIR = os.path.join(ROOT, "tests")
BUILD_DIR = os.path.join(ROOT, "build")
INCLUDE_DIR = os.path.join(ROOT, "include")

CXX = os.environ.get("CXX", "g++")
CXXFLAGS = ["-std=c++17", "-O2", "-Wall", "-Wextra", "-I", INCLUDE_DIR]
TIMEOUT = float(os.environ.get("OJ_TIMEOUT", "10"))

GREEN, RED, YELLOW, DIM, RESET = "\033[32m", "\033[31m", "\033[33m", "\033[2m", "\033[0m"
if os.name == "nt" and not os.environ.get("WT_SESSION"):
    # 老控制台不支持 ANSI，直接关掉颜色
    GREEN = RED = YELLOW = DIM = RESET = ""


def discover():
    """返回 [(算法名, 源文件绝对路径)]，按名字排序。"""
    found = []
    for base, _dirs, files in os.walk(ALGO_DIR):
        for f in files:
            if f.endswith(".cpp"):
                full = os.path.join(base, f)
                rel = os.path.relpath(full, ALGO_DIR)[: -len(".cpp")].replace(os.sep, "/")
                found.append((rel, full))
    found.sort()
    return found


def tests_of(name):
    d = os.path.join(TEST_DIR, name)
    if not os.path.isdir(d):
        return []
    ins = sorted(f for f in os.listdir(d) if f.endswith(".in"))
    return [os.path.join(d, f) for f in ins]


def build(name, src):
    exe = os.path.join(BUILD_DIR, name.replace("/", "__") + (".exe" if os.name == "nt" else ""))
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    t0 = time.time()
    proc = subprocess.run([CXX] + CXXFLAGS + [src, "-o", exe], capture_output=True, text=True)
    return exe, proc, time.time() - t0


def normalize(text):
    lines = [ln.rstrip() for ln in text.replace("\r\n", "\n").replace("\r", "\n").split("\n")]
    while lines and lines[-1] == "":
        lines.pop()
    return "\n".join(lines)


def run_one(exe, in_path, verbose=False):
    with open(in_path, "r", encoding="utf-8", errors="replace") as f:
        data = f.read()
    t0 = time.time()
    try:
        proc = subprocess.run([exe], input=data, capture_output=True, text=True,
                              timeout=TIMEOUT, encoding="utf-8", errors="replace")
    except subprocess.TimeoutExpired:
        return False, "TIME LIMIT", "", "", time.time() - t0
    return True, proc.stdout, proc.stderr, str(proc.returncode), time.time() - t0


def judge(name, in_path, out_text):
    """返回 (ok, detail)。优先用 check.py。"""
    expected_path = in_path[:-3] + ".out"
    check_py = os.path.join(os.path.dirname(in_path), "check.py")

    if os.path.exists(check_py):
        tmp = os.path.join(BUILD_DIR, "_out.txt")
        os.makedirs(BUILD_DIR, exist_ok=True)
        with open(tmp, "w", encoding="utf-8") as f:
            f.write(out_text)
        args = [sys.executable, check_py, in_path, tmp]
        if os.path.exists(expected_path):
            args.append(expected_path)
        p = subprocess.run(args, capture_output=True, text=True)
        return p.returncode == 0, (p.stdout + p.stderr).strip()

    if not os.path.exists(expected_path):
        return False, "missing %s" % os.path.basename(expected_path)
    with open(expected_path, "r", encoding="utf-8", errors="replace") as f:
        expected = f.read()
    if normalize(out_text) == normalize(expected):
        return True, ""
    return False, "wrong answer"


def main():
    ap = argparse.ArgumentParser(description="编译并测试所有图算法")
    ap.add_argument("--list", action="store_true", help="只列出算法")
    ap.add_argument("--build", action="store_true", help="只编译")
    ap.add_argument("--algo", default="", help="按名字子串过滤")
    ap.add_argument("--chapter", default="", help="按章节目录过滤，如 ch06")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--jobs", type=int, default=0, help="保留参数，当前串行编译")
    args = ap.parse_args()

    algos = discover()
    if args.chapter:
        algos = [a for a in algos if a[0].startswith(args.chapter.rstrip("/") + "/")]
    if args.algo:
        algos = [a for a in algos if args.algo.lower() in a[0].lower()]

    if not algos:
        print("没有找到算法源文件（algo/**/*.cpp）")
        return 1

    if args.list:
        print("%-46s %s" % ("ALGORITHM", "TESTS"))
        for name, _ in algos:
            print("%-46s %d" % (name, len(tests_of(name))))
        return 0

    if shutil.which(CXX) is None:
        print("找不到编译器 %r，请安装 MinGW-w64/g++ 或用 CXX 环境变量指定。" % CXX)
        return 1

    print("=" * 72)
    print("编译器: %s   算法数: %d   超时: %.0fs" % (CXX, len(algos), TIMEOUT))
    print("=" * 72)

    os.makedirs(BUILD_DIR, exist_ok=True)
    total = passed = 0
    failed = []
    build_failed = []

    for name, src in algos:
        exe, proc, dt = build(name, src)
        if proc.returncode != 0:
            build_failed.append(name)
            print("%s[BUILD FAIL]%s %-44s %5.1fs" % (RED, RESET, name, dt))
            print(DIM + proc.stderr[:2000] + RESET)
            continue
        if proc.stderr.strip():
            print("%s[warning]%s %s" % (YELLOW, RESET, proc.stderr.strip().splitlines()[0]))

        cases = tests_of(name)
        if args.build:
            print("%s[ok]%s %-44s (%d tests)" % (GREEN, RESET, name, len(cases)))
            continue
        if not cases:
            print("%s[no tests]%s %s" % (YELLOW, RESET, name))
            continue

        npass = 0
        for in_path in cases:
            total += 1
            alive, out, err, code, rt = run_one(exe, in_path, args.verbose)
            case = os.path.basename(in_path)[:-3]
            if not alive:
                ok, detail = False, "TIME LIMIT"
            elif code != "0":
                ok, detail = False, "runtime error (exit %s)" % code
            else:
                ok, detail = judge(name, in_path, out)
            if ok:
                npass += 1
                passed += 1
            else:
                failed.append((name, case, detail, in_path, out))
        status = GREEN + "[PASS]" + RESET if npass == len(cases) else RED + "[FAIL]" + RESET
        print("%s %-44s %d/%d  %5.2fs" % (status, name, npass, len(cases), dt))

    print("-" * 72)
    print("测试用例: %d 通过, %d 失败, 共 %d" % (passed, total - passed, total))
    if build_failed:
        print("编译失败: %s" % ", ".join(build_failed))
    if failed:
        print("失败明细:")
        for name, case, detail, in_path, out in failed:
            print("  - %s [%s] %s" % (name, case, detail))
        if args.verbose:
            for name, case, detail, in_path, out in failed[:5]:
                print("\n--- %s / %s ---" % (name, case))
                print("input:", in_path)
                print("got:\n%s" % out[:1000])
    ok = not failed and not build_failed
    print("结果: " + (GREEN + "ALL PASS" + RESET if ok else RED + "FAILED" + RESET))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
