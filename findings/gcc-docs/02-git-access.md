<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Anonymous read-only Git access

来源：https://gcc.gnu.org/git.html
读取时间：2026-12-08

## 关键要点

### 1. 官方 clone 命令
```
git clone https://gcc.gnu.org/git/gcc.git SomeLocalDir
```
- 若本地已有副本，用 `--reference original-gcc --dissociate` 避免重复下载。
- 官方也提到：如果自己拥有那个副本，"you probably want to use separate worktrees instead of multiple clones"。

### 2. Generated files（重要——我克隆时踩的坑相关）
- 源码树含 Bison / Autoconf / Gperf 等工具生成的文件。
- **用 Git 访问源码时现在必须要 Bison**；其它生成文件都在树里，故无这些工具也能构建。
- Git checkout/update **不保证**生成文件的时间戳晚于源文件。
- `contrib/gcc_update` 修正所有生成文件的时间戳（解决 make 误判需要重新生成的问题）。

### 3. git pull 冲突
- 拉更新时 autoconf 生成文件（如 gcc/configure）常有冲突；若没改生成文件/源文件，可 `git checkout` 放弃本地差异再 pull。
- 想保留改动：本地分支 / `git stash` + `git stash pop` / `git pull --rebase`。

### 4. Branches and Tags（我必须遵守的命名）
- 分支 `releases/gcc-SERIES` 是 release branch。
- tag 格式 `releases/gcc-X.Y.Z`（GCC 5+ 规则：Y 非零、release 的 Z 为零）。
- 例：`releases/gcc-10`（分支）、`releases/gcc-9.3.0`（tag）。
- 查看分支到创建点的 log：`git log origin/releases/gcc-9 ^origin/master`。

### 5. Worktrees
- `git worktree add ../gcc-9 releases/gcc-9`
- `git worktree add -b project ../project master`

### 6. Repository Layout（分支命名空间）
- `refs/heads/master` — 主开发版（**改代码应基于这个**）
- `refs/heads/releases/*` — release branches
- `refs/heads/devel/*` — 专题开发分支
- `refs/tags/*`
- `refs/vendors/*` — 厂商分支
- `refs/users/*` — 个人开发者分支
- `refs/dead/heads/*` — 完成/废弃分支
- 下载额外分支：`git config --add remote.origin.fetch "+refs/dead/heads/*:refs/remotes/origin/dead/*"` 再 `git fetch origin`
- `git ls-remote` 列出服务器全部 refs。

### 7. 官方上游与我的镜像
- 官方只读地址是 `gcc.gnu.org/git/gcc.git`。
- 我的 `src-git/gcc` remote 是 `https://github.com/gcc-mirror/gcc.git`（gcc-mirror 镜像）。
- 两者内容对应，但**提交补丁的目标不是 GitHub**——见 01-contribute.md。

## 与当前会话的关系
- src-git 是 `blob:none` partial clone（`remote.origin.partialclonefilter=blob:none`），
  索引 0 条、磁盘只 checkout 了 6216/165772 文件。这份文档没直接讲 partial clone，
  但"Generated files"一节说明 git checkout 需要正确的文件与时间戳 → 补索引/补齐 checkout 是前提。
- handoff 里 A2 的修复步骤（`git read-tree HEAD && git checkout -- .`）与官方 git 工作流一致。
