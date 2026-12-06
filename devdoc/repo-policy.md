# GOPI.md chat-policy 围栏的设计说明（repo-policy）

本文记录 `GOPI.md` 里那段 ` ```chat-policy ` 围栏为什么这么写、匹配机制是什么、
验证了到什么程度、什么没验证。本文件是 devdoc，不是规则；可复用的事实以源码为准。

## 1. 设计理由

### 为什么需要这份文件

工作目录从 `/mnt/sda1/gccdev` 改到 `/home/nick/work/cxx-hunt` 后，原有的本机策略文件
（从另一台机器复制来，第 1617 行是 `prompt *`）不再适用：它把 `gcc`、`make`、`ls`、
`find` 全部归到「需要请示」，实测连 `pwd`、`ls`、`grep -n x file` 都会被拦，
工作完全停摆。本仓库需要自己的策略文件，让编译/比对/只读命令直接跑，
把「请示」留给真正需要人判断的命令。

### 定位边界

- **项目本地策略**：非 Rule、不编号、不上游。上游 `PROJECT.md` 的规则正文优先于本文件。
- 本文件的围栏只决定 gopi 会话的**命令放行边界**（写边界 judge），不改任何 git ref、不改规则正文。
- 定位为「本地」是有意的：放行清单针对本机这台 C++ 缺陷猎取工作机（gcc16 + gcc11 + clang13 三方对照），
  换一台机器不应默认继承。

### 放行 vs 请示的划分原则

| 类别 | 决策 | 理由 |
|---|---|---|
| 编译器 / binutils（gcc、g++、cc1plus、clang、ld、as、nm、objdump、readelf…） | allow | 这是本仓库的核心工作，每条都请示等于停摆 |
| 只读 shell 工具（ls、cat、grep、find、awk、sed、wc、head、tail、sort、diff、xxd、od…） | allow | 无副作用，取证高频 |
| `git` 只读 + 正常提交（status/log/diff/show/ls-files/rev-parse/branch/remote/add/commit/push） | allow | 日常版本控制动作 |
| `go build` / `go test` / `go vet` | allow | 构建与测试，与 make 同类 |
| `gopi task` / `session` / `log` / `memory` / `config` | allow | 常用子命令，只读或本地 ledger 操作 |
| 提权 / 包管理 / 网络外发（sudo、apt、systemctl、curl、wget、ssh、scp） | prompt | 影响本机系统状态或把数据发出本机，需人判断 |
| 会移动 ref 的 git 写法（reset、rebase、checkout、merge） | prompt | 改写历史或覆盖工作区，属不可逆/共享影响动作 |
| 其他一切（末行 `prompt *`） | prompt | 白名单之外默认请示，不默认放行 |

**不写 `forbidden`**：没有哪条命令是「错到不该跑、问都不该问」的；
危险命令落到 prompt，由操作员决定，而不是被程序替他判死。

## 2. 匹配机制（源码实测，不是猜测）

依据 `internal/chatpolicy/parse.go`、`decide.go`、`decision.go`（本机 `gopi` 源码树）：

### 2.1 围栏识别

- 只有 ` ```chat-policy ` 代码块**内部**的行才是规则；围栏外的散文永不解析为规则。
- 允许多个围栏，按文件顺序拼接；空行与 `#` 注释行跳过。
- 围栏必须闭合；未闭合会被报为解析错误（`ParseError`，带行号）。
- 决策词只有三个：`allow`、`prompt`、`forbidden`，**大小写敏感**。

### 2.2 规则行语法

```
<decision> <word> <word> … [*]
```

- `*` 只能在**最后一个词**，表示「任意剩余词」（可匹配零个词）；出现在中间是解析错误。
- **每条 allow 一律以 ` *`（星号前有空格）结尾**。这是本表遵守的书写约定，
  来自 briefing 的明确要求（其记录的实测坑是「`allow ls` 挡不住 `ls -la`」）。
  统一后缀让每条规则都明确表达「这个动词 + 任意参数」，不会因为写法不一致
  而在某条规则上漏掉参数匹配，也便于人工逐条核对。本表所有 allow 无例外地遵守。

### 2.3 决策算法

1. 一条规则匹配当且仅当它的**词序列是命令词序列的前缀**；末尾 `*` 匹配任意剩余词。
2. **最长前缀优先**：`allow git status` 胜过 `prompt git`（更具体的句子才是本意）。
3. **等长时先出现的行优先**：`decideOne` 用严格大于（`spec > bestLen`），
   后面的等长规则不会顶掉前面的——所以规则表的**行序是语义**，不能重排或去重。
4. 末尾 `*` 的具体度为 0，因此 `prompt *` 输给所有其他命中的规则，正是兜底该有的行为。

### 2.4 复合命令

- 管道 / `&&` / `;` / `2>&1` 等会把命令行拆成多段（clause），每段独立判定。
- 整条命令取**最严格**的决策（forbidden > prompt > allow）。
- **任一段落到 `prompt *`（或没有任何规则命中）→ 整条被拒、请示操作员**。
  所以 `g++ a.cc && echo ok` 里的 `echo` 不在放行表 → 整条请示，
  想免请示就分成两条写。

### 2.5 冻结语义

- 围栏与 posture 在会话启动时解析一次并**冻结进进程**；运行中不再重读。
- 改完 `GOPI.md` 必须**重启会话**才生效。

## 3. 验证到什么程度

（本节的可执行命令与输出见任务报告 `## Verification` 的 `Ran:` 行。）

- **围栏语法人工可核对**：规则行逐条检查——决策词合法、`*` 只在末尾、
  每条 `allow` 都带 ` *` 后缀、末行是 `prompt *`、无 `forbidden`。
- **放行清单完整性**：与 briefing 给定的固定清单逐项比对，无遗漏、无夹带。
- **解析实测**：把同一份 `GOPI.md` 复制到临时工作目录，
  从该 cwd 启动 `gopi chat --once`（scripted `/help`，不触发 API），
  用启动行的 `N rules from <path>` 确认围栏被真实解析器读取、规则数正确、无解析错误。
  （若该项未跑，见下节「什么没验证」。）
- **基线改动核对**：`git diff --stat 6f584e0..HEAD` 只显示本 run 的两个文件。

## 4. 什么没验证

- **未在 `/home/nick/work/cxx-hunt` 里启动真实 `gopi chat --tools` 实测逐条命令的放行/拦截**。
  原因：本 run 只能在独立 clone 里写文件，不能改工作仓库的目录内容；
  加载器从 cwd 向上找，clone 的 cwd 不是 cxx-hunt。
  因此「在这条围栏下 `g++ …` 真的不问、`sudo …` 真的问」属于**推导**（基于源码语义），
  不是在该目录实测的事实。
- **未验证 `gopi chat` 的某个具体 dry-run / policy-check 子命令**——
  源码里没有专门的 `policy check` 子命令；`--verbose` 只打印规则数与来源，
  不逐条模拟判定。
- **未验证 fence 对环境变量前缀的兼容**：实测记录显示形如
  `LD_LIBRARY_PATH=... /mnt/sda1/.../g++ ...` 的环境变量前缀会顶掉「词 0」，
  可能落到兜底 `prompt *`。本围栏的 allow 是裸动词（`g++ *`），
  不带绝对路径词、也不带环境变量赋值词，因此这类命令是否命中**未在本 run 实测**。
  使用时若被拦，可拆成 `export LD_LIBRARY_PATH=...` 一条 + `g++ ...` 一条。
