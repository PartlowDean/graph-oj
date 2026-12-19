#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Special judge: 二分图最大匹配。

校验 (1) 输出是一个合法匹配；(2) 匹配数等于真实最大值（Kuhn 重算）。
用法: python check.py <input> <output> [expected]
"""
import sys


def main():
    inp, out = sys.argv[1], sys.argv[2]
    data = open(inp, encoding="utf-8").read().split()
    it = iter(data)
    nL = int(next(it))
    nR = int(next(it))
    m = int(next(it))
    adj = [set() for _ in range(nL + 1)]
    for _ in range(m):
        u = int(next(it))
        v = int(next(it))
        adj[u].add(v)

    # Kuhn 求最大匹配
    matchR = [0] * (nR + 1)

    def dfs(u, seen):
        for v in adj[u]:
            if v in seen:
                continue
            seen.add(v)
            if matchR[v] == 0 or dfs(matchR[v], seen):
                matchR[v] = u
                return True
        return False

    best = 0
    for u in range(1, nL + 1):
        if dfs(u, set()):
            best += 1

    tokens = open(out, encoding="utf-8").read().split()
    if not tokens:
        print("empty output")
        return 1
    k = int(tokens[0])
    if k != best:
        print("matching size %d, optimum %d" % (k, best))
        return 1
    if len(tokens) != 1 + 2 * k:
        print("expected %d numbers after k" % (2 * k))
        return 1
    usedL, usedR = set(), set()
    for i in range(k):
        u = int(tokens[1 + 2 * i])
        v = int(tokens[2 + 2 * i])
        if not (1 <= u <= nL and 1 <= v <= nR):
            print("endpoint out of range: %d %d" % (u, v))
            return 1
        if v not in adj[u]:
            print("edge (%d,%d) does not exist" % (u, v))
            return 1
        if u in usedL or v in usedR:
            print("vertex reused by edge (%d,%d)" % (u, v))
            return 1
        usedL.add(u)
        usedR.add(v)
    return 0


if __name__ == "__main__":
    sys.exit(main())
