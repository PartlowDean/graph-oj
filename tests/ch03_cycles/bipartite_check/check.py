#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Special judge: 二分图判定 + 染色合法性。

用法: python check.py <input> <output> [expected]
退出码 0 = 通过。
"""
import sys
from collections import deque


def main():
    inp, out = sys.argv[1], sys.argv[2]
    data = open(inp, encoding="utf-8").read().split()
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    adj = [[] for _ in range(n + 1)]
    for _ in range(m):
        u = int(next(it))
        v = int(next(it))
        adj[u].append(v)
        adj[v].append(u)

    # 标准答案：BFS 2-染色
    color = [-1] * (n + 1)
    truth = True
    for s in range(1, n + 1):
        if color[s] != -1:
            continue
        color[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if color[v] == -1:
                    color[v] = color[u] ^ 1
                    q.append(v)
                elif color[v] == color[u]:
                    truth = False

    tokens = open(out, encoding="utf-8").read().split()
    if not tokens:
        print("empty output")
        return 1
    got = tokens[0].upper()
    if got != ("YES" if truth else "NO"):
        print("wrong verdict: got %s, expect %s" % (got, "YES" if truth else "NO"))
        return 1
    if got == "NO":
        return 0

    if len(tokens) < n + 1:
        print("expected %d colors" % n)
        return 1
    c = [0] + [int(x) for x in tokens[1:n + 1]]
    for v in range(1, n + 1):
        if c[v] not in (0, 1):
            print("color of %d is not 0/1" % v)
            return 1
    for u in range(1, n + 1):
        for v in adj[u]:
            if c[u] == c[v]:
                print("edge (%d,%d) is monochromatic" % (u, v))
                return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
