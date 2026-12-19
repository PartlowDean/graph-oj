#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Special judge: 最小点覆盖的近似解。

校验 (1) 输出确实是一个点覆盖；(2) 大小不超过 2*OPT（n <= 20 时用暴力算 OPT）。
没有 .out 也能跑：OPT 现场暴力算。
用法: python check.py <input> <output> [expected]
"""
import sys


def main():
    inp, out = sys.argv[1], sys.argv[2]
    data = open(inp, encoding="utf-8").read().split()
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    edges = []
    for _ in range(m):
        u = int(next(it))
        v = int(next(it))
        edges.append((u, v))

    tokens = open(out, encoding="utf-8").read().split()
    if not tokens:
        print("empty output")
        return 1
    k = int(tokens[0])
    if len(tokens) != 1 + k:
        print("expected %d vertices after k" % k)
        return 1
    cover = [int(x) for x in tokens[1:]]
    if len(set(cover)) != k:
        print("duplicated vertex in cover")
        return 1
    if any(v < 1 or v > n for v in cover):
        print("vertex out of range")
        return 1
    S = set(cover)
    for u, v in edges:
        if u not in S and v not in S:
            print("edge (%d,%d) not covered" % (u, v))
            return 1

    if n <= 20:
        best = n
        for mask in range(1 << n):
            bits = bin(mask).count("1")
            if bits >= best:
                continue
            ok = True
            for u, v in edges:
                if not (mask >> (u - 1) & 1) and not (mask >> (v - 1) & 1):
                    ok = False
                    break
            if ok:
                best = bits
        if k > 2 * best:
            print("approximation too bad: %d > 2*%d" % (k, best))
            return 1
        print("ok: cover=%d, optimum=%d, ratio=%.2f" % (k, best, k / max(best, 1)))
    else:
        print("ok: cover=%d" % k)
    return 0


if __name__ == "__main__":
    sys.exit(main())
