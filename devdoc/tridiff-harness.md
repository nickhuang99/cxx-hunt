# tridiff harness — 四通道差分比对器

分支 `task/01a245e861f276158cf8615067b2ca56`，cut point `5990c3a`。

## Completed

### 1. `tools/tridiff.sh`（新增，`chmod +x`）

四通道（gcc16 driver / gcc16 cc1plus 直调 / gcc11 / clang13）差分比对器，输出固定
7 列 TSV：

```
file	driver	cc1plus	qflag	gcc11	clang	verdict
```

注意实际落地的是 **5 个编译器入口**、7 列：`qflag` 是 gcc16 driver 加 `-Q` 的
独立通道（不是额外的编译器），保留它是为了捕捉"只有 `-Q` 路径才触发"的前端缺陷
（`p102624` 实测就是这样）。

- 每通道 `timeout 20`（`--timeout=N` 可调）。
- 退出码归一化到 `0 / 1 / 4 / 124 / 134 / 139`（其它原样保留，不吞信息）。
- verdict 自动分类：`gcc16-only-crash` / `all-crash` /
  `gcc16-reject-clang-accept` / `agree` / `other`。
- 输入可给单个文件，也可给目录（递归 `*.C *.cc *.cpp *.cxx`，排序后逐个跑）。
- 零新依赖：bash + coreutils（`timeout dirname basename find sort readlink
  diff sed grep`），**不用 python**，理由见下。

### 2. 坑 A 的结构性修法：cc1plus 不再手写 include 路径

历史错误是 `cc1plus -fsyntax-only f.C` → `fatal error: type_traits: No such
file or directory` → `rc=1`，而 driver `rc=0`，被误读成"gcc16 前端拒绝"。

先试过手写 `-I <prefix>/include/c++/16.2.0`，**不行**；再试 `-iprefix` 推导重建，
**也不行**——因为 driver 真实搜索表有 10 条，包含 `-imultiarch` 带来的
`/usr/include/x86_64-linux-gnu`（`bits/wordsize.h` 在这里）、`.../backward`、
`.../include-fixed`，少任何一条都 fatal error。

最终修法是**问 driver 自己**：`g++ -###` 打印的正是它即将 exec 的 cc1plus 完整
argv，把那一行原样重放，include 语义逐字一致，且 install 目录 relocate 之后
依然一致（不硬编码任何路径）。

实测抽到的 argv：

```
/mnt/sda1/gccdev/install/bin/../libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
 -quiet -imultiarch x86_64-linux-gnu
 -iprefix /mnt/sda1/gccdev/install/bin/../lib/gcc/x86_64-pc-linux-gnu/16.2.0/
 -D_GNU_SOURCE <file> -quiet -dumpdir a- -dumpbase <base> -dumpbase-ext .C
 -mtune=generic -march=x86-64 -std=c++20 -fsyntax-only -o /dev/null
```

自证开关 `--include-check`：用同一个文件取两边 `-v` 的 `<...>` 搜索表，
`readlink -f` 归一软链后比较路径**集合**（driver 把 `<prefix>/include` 插在系统链
中间，`-isystem` 只能放最前，顺序差异不影响结果，故比集合不比字面顺序）。

### 3. 坑 B 的结构性修法：退出码一律重定向后取 `$?`

全脚本只有一个通道出口：

```bash
run_channel() { timeout "$TIMEOUT" "$@" >/dev/null 2>&1; echo $?; }
```

`cmd | head; echo $?` 拿的是 `head` 的码——这个错误在历史上真实发生过两次
（一次取退出码，一次取崩溃栈：GCC 超长 lambda 类型名把栈淹掉）。README 里把
两条都写成反例。

### 4. 两个运行期副作用 / 误判，在验证阶段发现并修掉

- **写出 `a-<base>.s`**：`-###` 的 argv 里有 `-dumpdir a-`，重放时 cc1plus 会在
  **当前工作目录**生成汇编文件（实测 `git status` 冒出 `a-p104358.s` 与
  `cases/orig/*.s`）。`--include-check` 取搜索表时把 `-o` 与 `-dumpdir` 两对整对
  丢弃并强制 `-o /dev/null`，修完后同一次运行 `git status --porcelain` 只剩两个
  待提交文件。
- **超时冒充 `agree`**：用 `CLANG=<慢脚本>` 造 124 时，五列 `1 1 1 1 124` 一度被
  判成 `agree`。已改为：任何通道 124 且无崩溃证据 → 一律 `other`（超时是"不可
  判定"，不许冒充一致）。

### 5. 文档

- `tools/README.md`：用法、5 入口 × 退出码表、verdict 判据表、两个坑的反例与
  证伪方法。
- 本报告。

## Verification

全部在 worktree 根 `/home/nick/workspace/gopi-01a245e861f276158cf8615067b2ca56`
下真跑，输出原样粘贴。

### 验收 1：`p99505` → `139 139 139 4 1`，verdict=`all-crash`

```
$ ./tools/tridiff.sh cases/orig/p99505.C
file	driver	cc1plus	qflag	gcc11	clang	verdict
cases/orig/p99505.C	139	139	139	4	1	all-crash
```

### 验收 2：`p104358` → cc1plus 列为 `0`（与 driver 的 `0` 一致）

```
$ ./tools/tridiff.sh cases/orig/p104358.C
file	driver	cc1plus	qflag	gcc11	clang	verdict
cases/orig/p104358.C	0	0	0	1	0	other
```

cc1plus 从历史上的 `1` 变成 `0`，与 driver 一致——坑 A 修好。

同一条命令附带的自证（include 搜索表逐条相同）：

```
$ ./tools/tridiff.sh --include-check cases/orig/p104358.C
tridiff: include 搜索表一致（10 条路径逐字相同）
file	driver	cc1plus	qflag	gcc11	clang	verdict
cases/orig/p104358.C	0	0	0	1	0	other
```

注意该用例的 verdict 是 `other` 而不是 `agree`：gcc16 三个入口都收（0/0/0），
clang 也收（0），但 gcc11 拒（1）。这是 gcc11→gcc16 之间的真实行为变化，
不是崩溃，也不是 gcc16 的问题，落 `other` 是对的。

### 验收 3：`cases/orig/` 目录递归，6 个文件跑完不挂

```
$ ./tools/tridiff.sh cases/orig/
file	driver	cc1plus	qflag	gcc11	clang	verdict
cases/orig/p102624.C	0	0	1	0	0	other
cases/orig/p102728.C	1	1	1	1	0	gcc16-reject-clang-accept
cases/orig/p104091.C	1	1	1	1	1	agree
cases/orig/p104113.C	1	1	1	1	1	agree
cases/orig/p104358.C	0	0	0	1	0	other
cases/orig/p99505.C	139	139	139	4	1	all-crash
$ echo $?
0
```

6 个文件全部出结果，脚本退出码 0。

值得记一笔的副产品：`p102624` 的 driver 与 cc1plus 都是 `0`，唯独 `-Q` 通道
`rc=1` 并打印 "Please submit a full bug report" —— 也就是说这个用例的 ICE
**只有走 `-Q` 路径才触发**，单独看 driver 会漏掉。这是保留 `qflag` 通道的直接
理由，也解释了它为什么落 `other`（gcc16 自己的三个入口说法不一致）。

### 超时归一化

```
$ CLANG=/home/nick/.gopi/sessions/01a245e8-61f2-7615-8cf8-615067b2ca56/slowfake.sh \
  ./tools/tridiff.sh --timeout=2 --no-header cases/orig/p104091.C
cases/orig/p104091.C	1	1	1	1	124	other
```

（慢脚本本体在会话证据目录，不入 git 树。）

### 干净收尾

```
$ git status --porcelain
?? tools/README.md
?? tools/tridiff.sh
```

无 `*.s` 等临时产物残留。

## Not Done

- **只验证了 4 通道的 Linux/x86_64 单机配置**。`G16/CC1/G11/CLANG` 都可用环境变量
  覆盖，但没有在第二台机器上实跑过；`-###` 抽取依赖 g++ 的固定输出格式。
- **clang13 的 libstdc++ 头文件路径硬编码**为 `/usr/include/c++/11` 与
  `/usr/include/x86_64-linux-gnu/c++/11`。换发行版/换 libstdc++ 版本会假失败。
  正确做法是问 clang 自己的 `-v`，本轮未做（会与坑 A 的"问编译器自己"原则统一，
  属于下一步）。
- **verdict 判据只覆盖本轮见到的形态**。`other` 目前吞掉了几种不同情况
  （gcc16 内部通道分歧、gcc11 与 gcc16 行为不同、超时），报告里靠人看列值区分。
  如果 `other` 积累到一定数量，应拆成更细的分类。
- **未接入 CI / 未做回归测试**。这个脚本的价值是交互式取证，本身没有测试用例；
  README 里的三个验收命令就是它目前唯一的回归面。
- **`-Q` 通道与 `p102624` 的关系未深挖**（只记录了"只有 `-Q` 会 ICE"这一事实）。
  根因定位属于另一个任务，不在本轮范围。
