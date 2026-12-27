# cxx-hunt — 项目本地策略（GOPI.md）

> **定位**：这份文件是**项目本地策略**，不是 Rule、不编号、不上游。它只服务于「在本仓库目录里干活时，哪些 shell 命令不必逐条请示」这一件事。
> 上游 `PROJECT.md` 的规则正文优先于本文件；本文件里的 `chat-policy` 围栏只决定 gopi 会话的**命令放行边界**。

## 作用域限制（先读这一条）

围栏加载器从**当前工作目录 cwd 向上逐层查找**，在第一个能给出答案的目录停下。
因此本文件**只对从 `/home/nick/work/cxx-hunt` 或其子目录启动的 gopi 会话生效**。
从别处（例如 `/mnt/sda1/gccdev`、`/home` 或任意别的项目）启动的会话看不到它，
会退回内置默认表（唯一一行 `prompt *`），每条命令仍会被逐条请示。
换目录、换终端不会绕过这一限制——它由启动时的 cwd 决定。

围栏在会话启动时被冻结进进程；改完本文件后需要**重启会话**才生效。

## chat-policy 围栏

下面这段是给机器读的规则表。语法与语义见 `devdoc/repo-policy.md`。
每条 `allow` 都以 ` *`（星号前有空格）结尾；末行 `prompt *` 兜底；不写 `forbidden`。

```chat-policy
# ---- 编译器 / binutils / 常用只读工具 ----
allow gcc *
allow g++ *
allow cc1plus *
allow clang *
allow clang++ *
allow cc *
allow ld *
allow as *
allow nm *
allow objdump *
allow readelf *
allow make *
allow time *
allow file *
allow wc *
allow head *
allow tail *
allow sort *
allow uniq *
allow diff *
allow cmp *
allow sha256sum *
allow md5sum *
allow awk *
allow sed *
allow grep *
allow find *
allow ls *
allow cat *
allow printf *
allow xxd *
allow od *

# ---- git：只读 + 正常提交（不含会移动 ref 的写法）----
allow git status *
allow git log *
allow git diff *
allow git show *
allow git ls-files *
allow git rev-parse *
allow git branch *
allow git remote *
allow git add *
allow git commit *
allow git push *

# ---- go：构建与测试 ----
allow go build *
allow go test *
allow go vet *

# ---- gopi：常用子命令 ----
allow gopi task *
allow gopi session *
allow gopi log *
allow gopi memory *
allow gopi config *

# ---- 请示：外部网络 / 提权 / 会移动 ref 的 git 写法 ----
prompt sudo *
prompt apt *
prompt systemctl *
prompt curl *
prompt wget *
prompt ssh *
prompt scp *
prompt git reset *
prompt git rebase *
prompt git checkout *
prompt git merge *

# ---- 兜底：任何未命中的命令交给操作员 ----
prompt *
```

## 这个仓库是什么

- `findings/` —— 判定报告（每份都区分「实测」与「推断」）。
- `cases/` —— 最小复现用例，每个都能独立编译；生成器在 `tools/`，生成物不进 git。
- `tools/` —— 比对与生成脚本（gcc / clang 多通道对照、变异、矩阵）。
- `devdoc/` —— 方法与流程，以及本策略的设计说明。

## 本机编译器（环境，不是项目的一部分）

三方对照点，全部在仓库之外，路径写死在本机：

| 角色 | 绝对路径 |
|---|---|
| GCC 16.2.0（主） | `/mnt/sda1/gccdev/install/bin/g++` |
| GCC 16.2.0 的 cc1plus（绕过 driver 的唯一通道） | `/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus` |
| GCC 11.4.0（系统对照） | `/usr/bin/g++` |
| clang 13.0.1（第三对照） | `/usr/local/bin/clang++` |

跑 GCC 16 必须带运行时库路径，否则裸运行报 `GLIBCXX_3.4.32 not found`：

```
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
```

## 两个已经踩过的方法坑

1. **cc1plus 直调不继承 driver 的 `-I`** → 会假报 `type_traits: 没有那个文件或目录`。看着像编译器差异，其实是用例没编译到；直调 cc1plus 时必须自己补齐头文件搜索路径。
2. **退出码不能经管道取** → `cmd | head; echo $?` 拿到的是 `head` 的退出码，不是编译器的。要取编译器退出码得让它直接运行（如 `cmd > file; echo $?`），或用 `${PIPESTATUS[0]}`。

## 匹配的三个要点（速查）

- 逐词前缀匹配，**最长前缀优先**；末尾 `*` 表示「任意剩余词」且不增加具体度。
- **等长时先出现的行优先**——所以 narrower 的 `prompt git reset *` 与 `allow git status *` 各自独立命中，互不遮蔽。
- **复合命令拆段，任一段落到 `prompt *` 则整条被拒**。`g++ a.cc && echo ok` 里 `echo` 不在放行表 → 整条请示。想免请示就分两条写。

## cppreference 编辑规则（管理员 Cubbi 192702 定的规矩，2026-12-24 起必读）

1. 一页一个 example（两件事写同一代码块）；不要第二个 {{example}}。
2. 要典型用例，不要冷门/炫技（obscura）；工具型例子不进 reference example。
3. example 代码内不写长注释、不引标准条文（[xxx]/N）；说明放 example 上方 description 或 Notes。
4. atomic_ref 存活期间不得直接读写原对象（UB）——用 ref.load()，或离开块后再读原变量。
5. terminate handler 用 abort() 不能返回；exit() 在 terminate 路径会跑 atexit/静态析构不安全。
6. wikitext 直接写 `<` 和 `&`，不要 HTML 转义（脚本必须 html.unescape 取回的文本）。
7. 先读该 feature 的 ISO 提案/原作者 example 明白目的；例子要真编译真运行（≥8 编译器 + 输出一致）。
全文与逐页清单：/home/nick/diabloforum/study/2026-12-24/13-报告-cppreference管理员回应汇总.md

## 22. 称呼规则（nick 2026-12-27 指令）

**规则**：以后统一称呼操作员为 **nick**（不再用「操作员」「黄先生」）。
来源：nick 2026-12-27 邮件「统一称呼，以后你们要统一称呼我为 nick」——发给每一个 Agent（包括 PM Agent）。
已确认本文件在写入前不含此条。
