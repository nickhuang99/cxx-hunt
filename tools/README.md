# tools/tridiff.sh — 四通道差分比对器

把"C++ 用例在哪个编译器上炸"这件事变成**一行固定宽度的 TSV**，并且结构性地
避免两类历史上反复把人骗过去的方法错误。

```
file	driver	cc1plus	qflag	gcc11	clang	verdict
cases/orig/p99505.C	139	139	139	4	1	all-crash
cases/orig/p104358.C	0	0	0	1	0	other
```

## 通道

| 列 | 通道 | 命令要点 |
|---|---|---|
| `driver` | gcc 16.2.0 driver | `<G16> -std=c++20 -fsyntax-only f.C` |
| `cc1plus` | gcc 16.2.0 前端**直调** | 重放 driver 自己打印的 cc1plus argv（见坑 A） |
| `qflag` | gcc 16.2.0 driver + `-Q` | 打印启用选项，多走一遍 driver→cc1 路径 |
| `gcc11` | 系统 g++-11 | `-fsyntax-only` |
| `clang` | clang 13 | `-fsyntax-only -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11` |

`qflag` 是独立证据通道而不是装饰：`cases/orig/p102624.C` 实测
driver/cc1plus 都是 0，唯独 `-Q` 触发 ICE（rc=1，输出含
"Please submit a full bug report"）。只看 driver 会漏掉这一类。

## 退出码归一化

每通道一律 `timeout 20 <cmd> >/dev/null 2>&1; rc=$?`，归一化后写入 TSV。

| 码 | 含义 |
|---|---|
| 0 | 接受（`-fsyntax-only` 无诊断） |
| 1 | 被拒：正常诊断错误（clang / gcc driver 都是这个码） |
| 4 | gcc **ICE**：前端内部错误时 gcc 的退出码 |
| 124 | `timeout` 超时（默认 20s，`--timeout=N` 可调） |
| 134 | SIGABRT（`abort()`，g++ 内部一致性检查失败常见） |
| 139 | SIGSEGV（段错误） |
| 其他 | 原样保留，不吞信息 |

"崩溃"在 verdict 里指 `4|134|139` 三者之一，不是"非 0"。

## verdict 分类

| verdict | 判据 |
|---|---|
| `all-crash` | gcc16 任一路崩溃 + gcc11 崩/ICE + clang 不接受 |
| `gcc16-only-crash` | gcc16 崩，而 gcc11 与 clang 都不崩 |
| `gcc16-reject-clang-accept` | gcc16 三通道**一致**非崩溃拒绝，clang 接受 → 误拒/假阳性候选 |
| `agree` | 五列全 0，或五列全非 0 且无崩溃 |
| `other` | 其余，含 **gcc16 内部通道分歧**、以及**任何通道超时** |

超时（124）不等于接受也不等于拒绝，**不参与任何一致判定**：只要有通道 124 且无崩溃
证据，一律落 `other`。实测：`CLANG=/path/slowfake.sh tools/tridiff.sh --timeout=2
cases/orig/p104091.C` → `1 1 1 1 124 other`（不是 `agree`）。

`other` 不是"没结论"，它是一句话结论：**gcc16 自己的三个入口说法不一致，不能代表
gcc16 整体说话**。`p102624`（-Q 触发 ICE）与 `p104358`（gcc11 拒、clang 收、
gcc16 收）都落在这一格，值得人眼看，但都不是 gcc16 崩溃。

## 两个坑（本工具存在的理由）

### 坑 A：cc1plus 直调不继承 driver 的 include 搜索路径

历史错误：手写 `cc1plus -fsyntax-only cases/orig/p104358.C` → `fatal error:
type_traits: No such file or directory` → `rc=1`，而 driver `rc=0`。
一眼看上去像"gcc16 前端拒绝"，实际是**假差异**。

手写 `-I install/include/c++/16.2.0` 也修不好：driver 真实搜索表有 10 条，
其中 `/usr/include/x86_64-linux-gnu`（`-imultiarch` 带来，`bits/wordsize.h`
在这里）、`.../c++/16.2.0/backward`、`.../include-fixed` 少任何一条都会
fatal error。

**结构性修法：问 driver 自己。** `g++ -### ` 打印的正是它即将 exec 的
cc1plus 完整 argv（含 `-imultiarch` / `-iprefix` / `-D_GNU_SOURCE` /
`-std` / `-quiet` / `-mtune` / `-march`）。把这个 argv 原样重放，include
语义与 driver 逐字一致，而且 **install 目录搬家/relocate 之后依然一致**
（推导不来硬编码路径）。

自证开关：

```bash
tools/tridiff.sh --include-check cases/orig/p104358.C
# tridiff: include 搜索表一致（10 条路径逐字相同）
```

`--include-check` 用同一个文件分别取两边 `-v` 的 `<...>` 搜索表，`readlink -f`
归一软链后比较**路径集合**（driver 把 `<prefix>/include` 插在系统链中间，
`-isystem` 只能放最前，顺序差异不影响能否找到 `type_traits`，故比较集合）。

### 坑 B：退出码不得经管道取

```bash
cmd | head; echo $?     # ← 拿的是 head 的退出码，永远是 0
```

同一类错误还有取崩溃栈：

```bash
g++ bad.C 2>&1 | head -30   # GCC 的超长 lambda 类型名会把栈淹掉/截断
```

本工具里**每个通道都是重定向后取 `$?`**，`run_channel()` 是唯一出口：

```bash
run_channel() { timeout "$TIMEOUT" "$@" >/dev/null 2>&1; echo $?; }
```

要崩溃栈时，先 `> file 2>&1` 落盘再读文件，绝不经管道。

## 用法

```bash
tools/tridiff.sh cases/orig/p99505.C          # 单个文件
tools/tridiff.sh cases/orig/                  # 目录递归（*.C/*.cc/*.cpp/*.cxx）
tools/tridiff.sh --include-check f.C          # 附带验证坑 A 已修好
tools/tridiff.sh -v f.C                       # stderr 打每通道原始 rc + 重放的 argv
tools/tridiff.sh --std=c++23 --timeout=60 f.C # 换标准 / 换超时
tools/tridiff.sh --no-header cases/orig/      # 便于管道后处理
```

编译器路径可用环境变量覆盖：`G16` `CC1` `G11` `CLANG`
（默认值见脚本头部，`LD_LIBRARY_PATH` 也由脚本设置为 gcc16 的 `lib64`）。

脚本退出码：`0` = 比对跑完（**不代表用例通过**，结论在 `verdict` 列）；
`2` = 参数错误/输入不存在；`3` = 某个通道可执行文件缺失。

## 依赖

零新依赖：bash + coreutils（`timeout` `dirname` `basename` `find` `sort`
`readlink` `diff` `sed` `grep`）。刻意不用 python —— 这个脚本的价值在于
"在任何一台有这四个编译器的机器上立刻能跑"，多一个解释器依赖就多一个失败面。
