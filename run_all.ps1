# run_all.ps1 —— Windows 薄封装，等价于 python run_all.py
# 用法: .\run_all.ps1            全部
#       .\run_all.ps1 --list     列出算法
#       .\run_all.ps1 --algo dijkstra
# 若提示"未数字签名/禁止运行脚本"，改用：
#   powershell -ExecutionPolicy Bypass -File .\run_all.ps1
# 或直接 python run_all.py
$ErrorActionPreference = 'Stop'
$py = Get-Command python -ErrorAction SilentlyContinue
if (-not $py) { $py = Get-Command python3 -ErrorAction SilentlyContinue }
if (-not $py) { Write-Error "找不到 python，请先安装 Python 3.8+"; exit 1 }

& $py.Source (Join-Path $PSScriptRoot 'run_all.py') @args
exit $LASTEXITCODE
