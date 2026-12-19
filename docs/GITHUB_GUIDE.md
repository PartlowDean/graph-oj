# 从零发布到 GitHub：保姆级操作手册

> 适用：Windows + 本机已有 Git / GitHub CLI。你的机器我已经检查过：
>
> | 项目 | 状态 |
> | :--- | :--- |
> | git | `2.54.0.windows.1` ✅ |
> | GitHub CLI (`gh`) | `2.92.0`，已登录 **PartlowDean**（含 `repo` 权限）✅ |
> | SSH 密钥 | `~/.ssh/id_ed25519` 已配置，`ssh -T git@github.com` 认证成功 ✅ |
> | 已有仓库 | `PartlowDean/leek-finance-rpg`（public）—— 说明账号能正常 push ✅ |
>
> **结论：你什么都不用装，只要"建仓库 + 推上去"两步。**

---

## 0. 先花 3 分钟搞懂 5 个词

| 词 | 意思 | 类比 |
| :--- | :--- | :--- |
| **repository（仓库）** | GitHub 上的一个项目文件夹，有版本历史 | 一个带"时光机"的网盘文件夹 |
| **commit（提交）** | 一次快照："我把这些文件改成了这样" | 游戏存档 |
| **remote（远程）** | 本地仓库关联的线上地址，习惯叫 `origin` | 网盘的同步目标 |
| **push（推送）** | 把本地 commit 传到远程 | 上传存档 |
| **clone（克隆）** | 把远程仓库整个下载到本地（含历史） | 从网盘下载整个文件夹 |

工作流永远是这三步：

```text
改文件  →  git add .  →  git commit -m "说明"  →  git push
（工作区）              （暂存）     （存档）        （上传）
```

**仓库链接**就是浏览器地址栏里的那个：`https://github.com/PartlowDean/仓库名`。
助教要的就是这个字符串 —— 所以仓库必须是 **Public**，否则他打不开。

---

## 1. 把仓库放到你想放的位置

现在这个 `graph-oj` 文件夹在
`C:\Users\lenovo\Documents\deepseek-harness\default-workspace\graph-oj`。
建议挪到 `E:\graph-oj`（跟其他作业放一起），**整个文件夹一起挪，别只挪里面的文件**：

```powershell
# 在 PowerShell 里执行（源路径按你实际情况改）
Copy-Item -Recurse "C:\Users\lenovo\Documents\deepseek-harness\default-workspace\graph-oj" "E:\graph-oj"
cd E:\graph-oj
```

> 之后所有命令都在**这个目录里**执行。判断标准：`dir` 能看到 `README.md` 和 `run_all.py`。

---

## 2. 方案 A（推荐）：一条命令建仓库并推送

`gh` 已经登录，直接：

```powershell
cd E:\graph-oj

git init -b main
git add .
git commit -m "feat: 图论与算法 OJ 大作业（C++17 面向对象实现 + 一键测试）"

gh repo create graph-oj --public --source=. --remote=origin --push
```

逐条解释：

| 命令 | 作用 |
| :--- | :--- |
| `git init -b main` | 把当前文件夹变成 git 仓库，主分支叫 `main`（GitHub 现在的默认名） |
| `git add .` | 把当前目录所有文件放进"暂存区"（`.gitignore` 里排除的不会进） |
| `git commit -m "..."` | 打第一个存档。**没有这一步，push 会失败**（空仓库没东西可推） |
| `gh repo create 名字 --public` | 在 GitHub 上创建同名公开仓库 |
| `--source=. --remote=origin` | 关联当前文件夹，远程名设为 `origin` |
| `--push` | 立刻把本地提交推上去 |

成功后终端会打印：

```text
✓ Created repository PartlowDean/graph-oj on GitHub
✓ Added remote https://github.com/PartlowDean/graph-oj.git
✓ Pushed commits to https://github.com/PartlowDean/graph-oj.git
```

**这个 `https://github.com/PartlowDean/graph-oj` 就是你要交的链接。**

随时可以再看一次：

```powershell
gh repo view --json url -q .url          # 打印链接
gh repo view --web                       # 用浏览器打开
```

---

## 3. 方案 B：网页建仓库 + 本地关联（理解原理用）

如果换了台电脑没装 `gh`，或者你想知道 `gh` 到底替你做了什么：

1. 浏览器打开 <https://github.com/new>
2. **Repository name** 填 `graph-oj`；**Public** 一定要选；
   *不要*勾 "Add a README"（本地已有 README，勾了会冲突）
3. 点 **Create repository**，页面会给你一个地址，形如
   `https://github.com/PartlowDean/graph-oj.git`
4. 本地执行：

```powershell
cd E:\graph-oj
git init -b main
git add .
git commit -m "first commit"
git remote add origin https://github.com/PartlowDean/graph-oj.git
git branch -M main
git push -u origin main
```

- `git remote add origin <地址>`：告诉本地"线上仓库在哪"，`origin` 只是这个地址的别名。
- `git push -u origin main`：推 `main` 分支上去，`-u` 记住默认目标，下次直接 `git push`。

> **第一次 push 要求登录**时：用户名填 `PartlowDean`，密码**不是**你的 GitHub 登录密码，
> 而是 Personal Access Token（网页 Settings → Developer settings → Personal access tokens →
> Generate new token，勾 `repo`）。你机器上 `gh` 已经配好了凭据助手，正常不会弹这个。

---

## 4. 验证：像助教一样检查一遍（必做）

推完不要只看网页能打开，**要模拟助教 agent 的流程**：

```powershell
# 1) 换一个全新目录，克隆你的仓库（能克隆 = 公开且完整）
cd $env:TEMP
Remove-Item -Recurse -Force graph-oj-test -ErrorAction SilentlyContinue
git clone https://github.com/PartlowDean/graph-oj.git graph-oj-test
cd graph-oj-test

# 2) 看 README 里写的命令能不能跑
python run_all.py
```

三条硬标准：

- [ ] `git clone` 不报错（不需要登录 = 仓库是 public）
- [ ] `python run_all.py` 最后打印 `结果: ALL PASS`，退出码 0
- [ ] 仓库里**没有** `build/`、`*.exe`、`*.o` 等编译产物（这些不该进 git）

再打开网页确认：README 里的表格、代码块、相对链接（`docs/CHECKLIST.md`）都能正常渲染。

---

## 5. 之后每次改代码：三句话循环

```powershell
cd E:\graph-oj
git status                     # 看看改了哪些文件
git add .                      # 或者 git add algo/ch06_weighted/bellman_ford.cpp（只加某个）
git commit -m "feat(ch06): 加入 Bellman-Ford"
git push
```

好习惯：

- 一个算法一个 commit，信息写清"改了什么"（`feat` 新增 / `fix` 修 bug / `docs` 文档）。
- 推之前先 `python run_all.py` 跑绿，别把红的推上去。
- 交作业前最后一次确认：`git log --oneline -5` 有记录、`git status` 是 `clean`。

---

## 6. 常见错误对照表

| 现象 | 原因 | 解决 |
| :--- | :--- | :--- |
| `remote: Permission to ... denied` | 账号没权限 / 登错号 | `gh auth status` 看是谁；`gh auth login` 重登 |
| `Authentication failed` | 用了登录密码 | 用 Personal Access Token，或改用 SSH（见下） |
| `fatal: remote origin already exists` | 已经加过远程 | `git remote -v` 查看；改地址用 `git remote set-url origin <新地址>` |
| `failed to push some refs` / `rejected` | 远程有你本地没有的提交（网页改过文件） | 先 `git pull --rebase origin main` 再 push |
| 网页上文件夹是灰的、点不进去 | 那是 **submodule** 引用 | 别把另一个 git 仓库整个塞进来，直接放文件 |
| 仓库打开 404 | 仓库是 **Private** | Settings → 最底下 Danger Zone → Change visibility → Public |
| push 卡住 / 超时 | 网络 | 开代理后 `git config --global http.proxy http://127.0.0.1:7890`（端口看你代理软件），或在 `~/.ssh/config` 里配 `ProxyCommand` |
| 中文文件名在网页上乱码/转义 | 没开 `core.quotepath` | `git config --global core.quotepath false`；**更稳的做法是文件名全用英文**（本仓库已如此） |
| 提示文件超过 100MB | GitHub 单文件硬限制 | 别提交教材 PDF / 视频；真要传用 Git LFS |
| Windows 上换行全变红 | CRLF/LF 差异 | 仓库已放 `.gitattributes` 约定 `text=auto`，一般不用管 |

改用 SSH 推送（你机器上密钥已配好，可以免 token）：

```powershell
git remote set-url origin git@github.com:PartlowDean/graph-oj.git
ssh -T git@github.com        # 看到 "Hi PartlowDean!" 就通了
git push
```

---

## 7. 交作业前的自检清单

- [ ] 仓库是 **Public**，用无痕窗口能打开
- [ ] README 第一屏就有"一条命令跑全部测试"，并且命令真的能跑
- [ ] `docs/CHECKLIST.md` 的算法清单与 `algo/` 里的文件一一对应，没有"写了但没实现"的
- [ ] 每个算法都有 2 组以上测试数据，`python run_all.py` 全绿
- [ ] 没有把 `build/`、`*.exe`、个人笔记、教材 PDF 提交上去
- [ ] 换行、编码统一（源文件 UTF-8 无 BOM，文件名英文）
- [ ] `git log` 能看出你的开发过程（不是一次性 dump）
- [ ] 链接用 `https://github.com/PartlowDean/...`（不要给 `git@github.com:...` 这种 SSH 地址，助教打不开）

---

## 8. 一页速查

```powershell
# 建仓库（只做一次）
cd E:\graph-oj
git init -b main && git add . && git commit -m "init"
gh repo create graph-oj --public --source=. --remote=origin --push

# 日常
git status
git add .
git commit -m "feat: xxx"
git push

# 看链接 / 打开
gh repo view --json url -q .url
gh repo view --web

# 克隆验证
git clone https://github.com/PartlowDean/graph-oj.git "$env:TEMP\t"; cd "$env:TEMP\t"; python run_all.py
```
