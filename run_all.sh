#!/usr/bin/env bash
# run_all.sh —— Linux / macOS 薄封装，等价于 python run_all.py
# 用法: ./run_all.sh            全部
#       ./run_all.sh --list     列出算法
#       ./run_all.sh --algo dijkstra
set -e
cd "$(dirname "$0")"
if command -v python3 >/dev/null 2>&1; then
  exec python3 run_all.py "$@"
else
  exec python run_all.py "$@"
fi
