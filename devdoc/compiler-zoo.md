# 本机编译器动物园（godbolt 式矩阵 runner）

日期：2026-12-06 · 仓库：cxx-hunt · 任务 `01a24854-b1c0`
前置：`findings/compiler-inventory.md`（盘点）、`devdoc/compiler-zoo-requirements.md`（需求）

> 一套「一段 C++ 代码 × 全部编译器版本」的本地检验设施。
> 一条 runner 血脉：`tools/zoo.sh`（实现）← `tools/matrix.sh`（兼容 wrapper）。
> 不并排维护第二套 runner；`out/` 与基线是原始产物，不进 git。

---

## 0. 30 秒上手

```bash
# 列出本机全部编译器条目（含 cxx_frontend 闸门与就绪状态）
tools/zoo.sh --list

# 跑一条用例（语法检查模式，默认 c++20），全部编译器一起跑
tools/zoo.sh --syntax-only --std=c++20 cases/calib/p99505.C

# 跑多条用例，输出矩阵 + 自动标分歧 + 每格诊断落 out/diag/
tools/zoo.sh --syntax-only --std=c++20 \
  p99505=cases/calib/p99505.C \
  h3mtxt=cases/openpr/h3mtxt_opv.C \
  constconst=cases/calib/const_const_int.C

# 完整编译（-c 到对象文件），与语法检查分开记录
tools/zoo.sh --full --std=c++20 cases/calib/p99505.C

# 回归：先存基线，再比对只报变化
tools/zoo.sh --std=c++20 --baseline baselines/cxx20 cases/calib/p99505.C
tools/zoo.sh --std=c++20 --diff-baseline baselines/cxx20 cases/calib/p99505.C
```

每次运行产出：

| 文件 | 内容 |
|---|---|
| `out/matrix.tsv` | 原始四元组 `case / compiler / rc / category` |
| `out/matrix.txt` | 矩阵表（行=编译器、列=用例、格=category，`*` 标分歧）+ 分歧明细 |
| `out/disagreements.tsv` | 分歧清单（case / 编译器 / 本格类别 / 多数派 / rc） |
| `out/diag/<case>.<compiler>.diag` | 每格诊断**原文**，整段落文件、不截断 |
| `out/summary.txt` | 一行总结 + 分类计数 |
| `out/diff.txt` | 仅回归模式：与基线的变化清单 |

---

## 1. 注册表：加新版本只加一行数据

`tools/compilers.tsv` 是唯一数据源。zoo.sh 不硬编码任何编译器路径。
TAB 分隔，列如下（空字段用 `-` 占位，**不要留空**——连续 TAB 会让 `read` 字段左移）：

| # | 列 | 含义 |
|---|---|---|
| 1 | `name` | 全矩阵唯一短名，稳定 |
| 2 | `path` | C++ 驱动绝对路径（与完整版本串共同确定身份） |
| 3 | `triple` | `-dumpmachine` 实测 |
| 4 | `default_std` | 无 `-std` 时 `__cplusplus` 实测值 |
| 5 | `max_std` | 被接受的最高 `-std` 拼写（文档用途） |
| 6 | `cxx_frontend` | `present` / `absent` —— **闸门**，见下 |
| 7 | `extra_env` | 逗号分隔 `VAR=value`，只注入编译器子进程 |
| 8 | `extra_flags` | 空格分隔编译参数 |
| 9 | `std_accepted` | 该条目接受的 `-std` 拼写全集，逗号分隔 |
| 10 | `notes` | 身份/来源/坑说明 |

### 1.1 加一个新编译器（标准流程）

1. **实测**六项字段（用 `--version` / `-dumpmachine` / `-x c++ -dM -E /dev/null` /
   逐个 `-std` 跑空 TU / 真实 C++ TU 编译）。照 `findings/compiler-inventory.md` §1 的命令。
2. **判 `cxx_frontend`**：`printf 'int main(){}\n' | <bin> -x c++ -fsyntax-only -` 成功才 `present`。
   gcc 家族还要确认 `cc1plus` 存在。absent 的条目留在表里但不进矩阵。
3. **探 `std_accepted`**：每个候选 `-std` 拼写跑一次空 TU，全录进第 9 列。
4. **加一行**到 `tools/compilers.tsv`。**不改任何代码**。
5. 验证：`tools/zoo.sh --list` 应出现新条目且 READY；`tools/zoo.sh --compilers <name> <一条用例>` 应产出格子。

### 1.2 去重

`/mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++` 是指向 `/usr/local/bin/clang-13`
的软链（`readlink -f` 实测），**不要单列**，否则矩阵多一列假分歧。
身份靠「绝对路径 + 完整版本串」，不靠短名（`gcc-16` 快照 vs 16.2 正式版不同）。

### 1.3 本机家底（9 条目实测）

| name | 路径 | 默认/最高 std | cxx_frontend | 特殊项 |
|---|---|---|---|---|
| gcc7 | /usr/bin/gcc-7 | NONE / NONE | **absent** | 仅 C，无 cc1plus |
| gcc9 | /usr/bin/gcc-9 | NONE / NONE | **absent** | 仅 C |
| gcc11 | /usr/bin/g++-11 | C++17 / c++23 | present | 系统 11.4.0 |
| gcc12 | /usr/bin/gcc-12 | NONE / NONE | **absent** | `-std=c++23 -fsyntax-only /dev/null` 会假成功，真实 TU 死于 cc1plus |
| gcc16 | /mnt/sda1/gccdev/install/bin/g++ | C++20 / c++26 | present | **LD_LIBRARY_PATH=.../lib64** |
| clang12 | /usr/local/bin/clang-12 | C++14 / c++2b | present | 需 `-isystem .../c++/11` |
| clang13 | /usr/local/bin/clang-13 | C++14 / c++2b | present | 同上；已知 ICE 校准点 |
| clang14sys | /usr/local/bin/clang-14 | C++14 / c++2b | present | 系统 14.0.0（commit 69ba522c…） |
| clang14src | /mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++ | C++14 / c++2b | present | 源码 14.0.6（commit 0b4c7538…） |

活跃 C++ 编译器 6 个（gcc11/gcc16/clang12/clang13/clang14sys/clang14src）。

---

## 2. 结果分类（核心，不是 0/非0）

`category` 取值与判据：

| 类别 | 触发 | 含义 |
|---|---|---|
| `ok` | rc=0 | 编译（且 -fsyntax-only 时）成功 |
| `error` | rc=1 且非下列 | 正常拒绝或普通编译失败 |
| `ICE` | rc∈{4,134,136,139} 或 stderr 含 `internal compiler error` / `Stack dump` / `Assertion … failed` | **编译器自身缺陷**，强信号 |
| `timeout` | rc=124/137 | 超时 |
| `unsupported-std` | stderr 含 `unrecognized command-line option '-std=` / `invalid value … in '-std=`，或 `std_accepted` 表不含该 std | **矩阵没覆盖**，不是失败 |
| `env-broken` | stderr 含 `fatal error: … file not found` / `cannot find -lstdc++` | 环境缺件，结果不可用于判定 |
| `not-ready` | cxx_frontend=absent 或二进制不存在 | 不参与矩阵投票 |

判定顺序（写死在 `categorize()`）：`ICE` → `unsupported-std` → `env-broken` → `error`。
原因：ICE 的 stderr 里也有普通 error 行，先判 error 会吞掉缺陷信号。

**为什么不能靠 rc!=0 分类**：本机 `-std=c++26` 在 gcc11 报 `unrecognized command-line option`
（rc=1），真实代码编译失败也是 rc=1，两者含义完全相反。能力表 + 文案双重判据才分得开。
实测证据见 `out/`（运行后）与本文件 §5 的校准表。

---

## 3. 读矩阵 / 判分歧

矩阵示例（三条已知答案，`--std=c++20`，语法模式）：

```
case         clang12  clang13  clang14src  clang14sys  gcc11   gcc12      gcc16   gcc7      gcc9
constconst   ok       ok       ok          ok          error*  not-ready  error*  not-ready not-ready
h3mtxt       error    error    error       error       error   not-ready  error   not-ready not-ready
p99505       error    error    error       error       ICE*    not-ready  ICE*    not-ready not-ready
```

读法：

- **行 = 编译器，列 = 用例，格 = category**。`*` 表示与多数派分歧。
- 多数派 = 该用例所有「参与投票」格里出现最多的 category。
- **不参与投票**：`not-ready`（没覆盖）、`unsupported-std`（矩阵没覆盖到该 std）、
  `env-broken`（环境坏）。把它们算进分歧会制造假分歧（例如 clang-13 在 c++26 下
  全列 unsupported-std，若参与投票会变成「全矩阵唯一异类」）。
- 每个分歧附 `case / 编译器 / 本格类别 / 多数派类别 / rc`，落 `out/disagreements.tsv`；
  对应诊断原文在 `out/diag/<case>.<compiler>.diag`（含当时完整编译参数与环境来源）。
- 一行总结：`N 个分歧（自动标出）` 打在矩阵后，`N=0` 也明确打印。

---

## 4. 已知坑（都实测过）

1. **`-std` 探测 ≠ 能编译 C++**：gcc-7/9/12 驱动认 `-std=c++23`，`-fsyntax-only /dev/null`
   成功，但真实 TU 死于 `cc1plus` 不存在。所以 `cxx_frontend` 闸门必须独立于 std 表。
2. **clang 缺 `<iostream>` 不是 clang 的错**：`/usr/local/bin/clang-12/13/14` 默认选中
   gcc-12 安装去找 `/usr/include/c++/12`（`libstdc++-12-dev` 未装），需显式
   `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`。
   注册表已声明；不单列会误报 `env-broken` 为「clang 拒绝标准程序」。
   `--gcc-toolchain=*` 全部无效，`--gcc-install-dir` 在 clang-13 上不支持。
3. **GCC 16.2 裸跑挂**：`GLIBCXX_3.4.32 not found`（系统 libstdc++ 只到 3.4.30）。
   注册表 `extra_env=LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`，
   只注入编译器子进程（runner 自身环境不被污染，避免 A 的库泄漏给 B）。
4. **退出码必须直取**：`"$bin" ... >"$diag" 2>&1; rc=$?`，绝不经过 `tee`/`head`/`$(...)`，
   否则 139/134/4 被管道末命令吞掉。
5. **诊断整段落文件**：GCC ICE 的类型名可长达数千字符，诊断不 head/grep/截断。
6. **崩溃格有 shell 噪声**：rc=139/134 时 bash 可能在 stderr 打印
   `Segmentation fault (core dumped)` job 通知——那是 shell 行为，不是编译器诊断，
   不影响 rc 直取，也不写进 diag 文件。
7. **别名不是分歧**：`c++20` 与 `c++2a`、`c++23` 与 `c++2b` 在 gcc-11/clang-13 上给同一
   `__cplusplus`。`std_accepted` 表按拼写记录，不按语义归并。
8. **软链去重**：见 §1.2。

---

## 5. 三条已知答案校准证据

判定标准：**复现不出即为 runner bug**。三条都在 2026-12-06 本机实测，
`--syntax-only --std=c++20`，逐格诊断落 `out/diag/`，矩阵格子与分歧如下。

### 5.1 p99505（`cases/calib/p99505.C` = `[] (decltype([]{})) {} ();`）

| 编译器 | 期望 | 实测 rc | 实测 category | 诊断首行 |
|---|---|---|---|---|
| gcc16.2 | ICE | **139** | `ICE*` | `g++: internal compiler error: Segmentation fault signal terminated program cc1plus` |
| gcc11.4 | ICE | **4** | `ICE*` | `g++-11: internal compiler error: Segmentation fault signal terminated program cc1plus` |
| clang13 | 干净拒绝 | **1** | `error` | `no matching function for call to object of type '(lambda at …)'` |
| clang12/14sys/14src | 拒绝 | 1 | `error` | 同上 |

分歧自动标出：`p99505 gcc11 ICE vs error(139? no, 多数派 error)`、`p99505 gcc16 ICE vs error`。
来源：`findings/clang13-crash.md`。

### 5.2 h3mtxt（`cases/openpr/h3mtxt_opv.C`）

6 个活跃 C++ 编译器**全部 `error`**（rc=1），无一分歧。
clang 首行 `error: non-type template argument is not a constant expression`（第 33 行
`std::conditional_t<isInline<T>(), …>`）；gcc 首行 `In instantiation of 'struct …Traits<…>'`。

### 5.3 const const int（`cases/calib/const_const_int.C`）

| 编译器 | 期望 | 实测 rc | 实测 category | 诊断首行 |
|---|---|---|---|---|
| gcc16.2 | 拒绝 | 1 | `error*` | `error: duplicate 'const'` |
| gcc11.4 | 拒绝 | 1 | `error*` | `error: duplicate 'const'` |
| clang12/13/14sys/14src | 接受 | 0 | `ok` | `warning: duplicate 'const' declaration specifier [-Wduplicate-decl-specifier]` |

分歧自动标出：`constconst gcc11 error vs ok`、`constconst gcc16 error vs ok`。

三条校准的矩阵输出、诊断原文与分歧清单保存在本任务证据目录
`/home/nick/.gopi/sessions/01a24854-b1c0-7003-83e1-fe25aeaf1314/`
（`zoo-calib4/`、`zoo-std26/`、`zoo-baseline/` 等），属 Rule 39 原始产物，不进 git。

---

## 6. 回归模式（--baseline / --diff-baseline）

```bash
# 存基线：把本次 matrix.tsv 与 summary.txt 写进 DIR
tools/zoo.sh --std=c++20 --baseline baselines/cxx20 CASES...

# 比对：只输出变化的格子，不重复未变部分
tools/zoo.sh --std=c++20 --diff-baseline baselines/cxx20 CASES...
```

变化分三类：

- `CHANGED <case> <compiler> <旧rc/旧category> -> <新rc/新category>`
- `ADDED <case> <compiler> <rc/category>`
- `REMOVED <case> <compiler> <rc/category>`

退出码：`0` = 无变化；`5` = 检测到变化（便于 CI 直接判回归）。
实测：同一输入比对 0 变化 rc=0；把 `--std` 从 c++20 改成 c++17 并少给一条用例，
`p99505 gcc11 4/ICE -> 1/error`、`gcc16 139/ICE -> 1/error` 与 9 个 REMOVED 全部报出，rc=5。

基线是原始产物，**不进 git**（`.gitignore` 的 `baselines/` / `*-baseline/`）。
进 git 的只有 runner（`tools/zoo.sh`、`tools/matrix.sh`）、注册表（`tools/compilers.tsv`）、
校准用例（`cases/calib/`）与本文档。

---

## 7. matrix.sh 兼容层

旧 `tools/matrix.sh` 的参数继续可用，它只做翻译后 `exec` 到 `zoo.sh`：

```
-c FILE  -m fsyntax|full  -C ID[,ID...]  -t N  -o DIR  -s STD  -l  -h
```

新功能（`--diff-baseline` / `--baseline` / 直接 CASE 参数）直接用 `tools/zoo.sh`。
不再维护第二套 runner。

---

## 8. 退出码

| rc | 含义 |
|---|---|
| 0 | 矩阵跑完（各格 rc 单独记录）；回归模式无变化 |
| 2 | 用法 / 配置错误 |
| 3 | 有用例文件缺失 |
| 4 | 有编译器 install 未就绪（格子记 not-ready，显式报告） |
| 5 | 回归模式检测到变化 |
