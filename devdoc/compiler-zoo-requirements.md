# 统一编译器 runner（godbolt 式）需求说明

日期：2026-12-06 · 仓库：cxx-hunt · 盘点任务 `01a24854-8b81`
下游任务：`01a24854-b1c0`（统一 runner 实现）

> 本文是**需求**，不是实现。每条需求后面标 **【实测依据】** 或 **【设计判断】**。
> 【实测依据】的条目来自 `findings/compiler-inventory.md` 的真实命令输出，
> 实现时不能改判；【设计判断】是这里提出的选择，实现时若发现更好的做法可以推翻。

---

## 0. 一句话

runner 的产出一个**判定**，不是一串日志。判定必须能让下游（缺陷上报/PR 判定）
直接回答：「同一个用例，编译器 A 和 B 给的结果**不一样的到底是什么**」，
并且**把「这个版本根本不支持这个 -std」和「支持但编译失败」分清楚** ——
这两者在缺陷判定里含义完全相反。

---

## 1. 版本 entry 的建模

### 1.1 为什么不能只存一个路径

**【实测依据】** 本机实测到的同一批编译器里，至少有三处「名字不足以确定身份」：

1. `gcc-7` / `gcc-9` / `gcc-12` **存在且能被驱动接受 `-std=c++17` 之类**，但
   `cc1plus` 不存在，任何真实 C++ 代码都会死在
   `cannot execute 'cc1plus': execvp: No such file or directory`。
   只看 `-std` 探测，会把它们误判成「支持 C++ 的编译器」。
2. `/usr/local/bin/clang-14` 与 apt 的 `clang-14` 是**两个不同的二进制**；本机现有的
   `/usr/local/bin/clang-14` 版本串带 commit `69ba522c…`，apt 的 `14.0.0-1ubuntu1.1`
   未必相同。更极端的是 PPA 的 `gcc-16` = `16-20260315-1ubuntu1~ppa1`（快照）
   与本机源码构建的 `16.2.0` —— **同叫 16，不同编译器**。
3. `/mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++` 是**软链**，
   `readlink -f` 指向 `/usr/local/bin/clang-13`。把它当独立 entry 会得到两个
   「一模一样」的 entry，矩阵里凭空多一列假分歧。

### 1.2 entry 必须有的字段

```yaml
- id:            "gcc-11"                    # 人读的短名，全矩阵唯一，稳定
  family:        "gcc"                       # gcc | clang
  version:       "11.4.0"                    # 从 version_line 解析出来的语义版本
  version_line:  "gcc-11 (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0"   # --version 首行原文
  cc:            "/usr/bin/gcc-11"           # C 驱动绝对路径
  cxx:           "/usr/bin/g++-11"           # C++ 驱动绝对路径（可与 cc 同一个文件）
  realpath:      "/usr/bin/x86_64-linux-gnu-gcc-11"   # readlink -f，去重靠它
  target:        "x86_64-linux-gnu"          # -dumpmachine
  cxx_frontend:  "present"                   # present | absent   ← 见 1.3
  default_std_cpp: "201703L"                 # 无 -std 时的 __cplusplus
  max_std_cpp:   "c++23"                     # 被接受的最新的 -std 拼写
  std_accepted_cpp: ["c++23","c++2b","c++20","c++2a","c++17","c++1z","c++14","c++1y","c++11","c++0x","c++98"]
  default_std_c:  "201710L"
  max_std_c:     "c2x"
  env:           {...}                       # 见 §3
  flags:         [...]                       # 见 §3
  provenance:    "system-apt"                # system-apt | ppa | apt.llvm.org | source-build | symlink
  notes:         ""
```

**设计判断**：`cc` 与 `cxx` 分开存，因为**本机真的存在只有 C 前端的条目**（1.1 第 1 条）。
用一个 `path` 字段再加 `lang` 参数也能跑，但会把「这个 entry 支持什么语言」推给调用方判断，
而它恰恰是矩阵里最容易搞错的地方。

### 1.3 `cxx_frontend` 必须是探测结果，不是推断

**【实测依据】** 判据（两者都要）：

```bash
# (a) 存在 C++ 驱动
[ -x /usr/bin/g++-11 ]
# (b) cc1plus 真的存在（gcc 家族）；clang 家族用 clang++ 本身即可
$(cc) -print-prog-name=cc1plus   # 或实测一次空翻译单元
printf 'int main(){}' | $cxx -x c++ -fsyntax-only - && echo present
```

实测中各条目的实际值：

| entry | `cxx_frontend` | 依据 |
|---|---|---|
| `gcc-7` | **absent** | `/usr/lib/gcc/x86_64-linux-gnu/7/cc1plus` 不存在 |
| `gcc-9` | **absent** | 同上，`9/cc1plus` 不存在 |
| `gcc-11` | present | `11/cc1plus` 存在 |
| `gcc-12` | **absent** | `12/cc1plus` 不存在 |
| `gcc 16.2.0`（源码） | present | 构建产物 |
| `clang-12/13/14` | present（二进制） | 但**头文件默认探测失败**，见 §3 |

`cxx_frontend: absent` 的 entry **不参与 C++ 矩阵**，但要留在清单里并且标注原因 ——
「本机有 gcc-12 这个二进制」和「本机能用 gcc-12 编 C++」是两件事，审计时要能看出来。

---

## 2. 结果分类（本需求的核心）

### 2.1 分类枚举

```yaml
outcome:
  - OK                    # 编译成功且（若要求运行）运行成功
  - UNSUPPORTED_STD       # 该版本不认这个 -std 拼写 —— 不是失败，是「矩阵没覆盖到」
  - COMPILE_ERROR         # 认得 -std，但代码编译不过 —— 可能是正确拒绝，也可能是缺陷
  - ICE                   # 编译器内部错误 / 崩溃 —— 强缺陷信号
  - LINK_ERROR            # 编译通过、链接失败（通常是环境问题，不是编译器判定）
  - RUNTIME_ERROR         # 编过了、跑挂了
  - ENV_BROKEN            # 环境缺件（头文件/库找不到），此结果**不可用于判定**
  - TIMEOUT
```

### 2.2 「不支持该 -std」 vs 「编译失败」怎么分 —— 退出码不够

**【实测依据】** 本机三种情形的退出码**完全一样**，都是 `1`：

```bash
# (1) 不支持的 -std —— gcc
$ /usr/bin/g++-11 -std=c++26 -fsyntax-only hello.cc
g++-11: error: unrecognized command-line option '-std=c++26'; did you mean '-std=c++20'?
rc=1

# (2) 不支持的 -std —— clang（措辞完全不同）
$ /usr/local/bin/clang-13 -std=c++26 -fsyntax-only hello.cc
error: invalid value 'c++26' in '-std=c++26'
rc=1

# (3) 真的编译失败（同样的 rc）
$ /usr/bin/g++-11 -std=c++17 -fsyntax-only bad.cc
rc=1
$ /usr/local/bin/clang-13 -std=c++17 -fsyntax-only bad.cc
rc=1
```

**结论：绝不能靠 `rc != 0` 分类。** 必须靠 `stderr` 的**结构化特征**，且要求
families 各写各的匹配规则：

| family | `UNSUPPORTED_STD` 的判据（互斥、必须先判） |
|---|---|
| gcc | stderr 含 `unrecognized command-line option` 且含 `-std=` 或 `-std ` |
| clang | stderr 含 `invalid value` 且含 `in '-std=` |
| 通用兜底 | **先用 §2.3 的能力探测矩阵判定**，命中「该 entry 不接受此 std」就不必编译 |

**设计判断（推荐做法）**：不要靠报错文案，靠**能力探测表**。
entry 建立时就把 `std_accepted_cpp` 全部探一遍（每个 -std 跑一次空翻译单元），
运行期遇到不在表里的 std → 直接记 `UNSUPPORTED_STD`，**根本不去编译**。
报错文案匹配只作为「表里没有但实际跑失败」时的二级兜底。

理由：文案会变（clang 12→13→14 文案已经改过一次措辞），表是自洽的。

### 2.3 「-std 探测通过」不等于「能编译」

**【实测依据】** 见 §1.1 第 1 条：`gcc-12 -std=c++23 -fsyntax-only /dev/null` **成功**，
但 `gcc-12 -std=c++23 hello.cc` 死于 `cc1plus` 不存在。

**需求**：`std_accepted_cpp` 这一个字段**不足以**下「OK」判定。
写入矩阵前必须有一道 `cxx_frontend == present` 的闸门，否则会把
「前端缺失」误报成「编译器在这个标准上失败了」—— 那是假缺陷。

### 2.4 ICE 与崩溃

**【实测依据 / 参考】** 本盘点没有制造 ICE（约束不允许跑构建/大规模用例），
所以这几个数值是**从既往经验带入的，不是本次实测**：

- `rc == 4`：GCC 的 ICE 约定退出码
- `rc == 139`（128+SIGSEGV）/ `134`（SIGABRT）：崩溃
- stderr 含 `internal compiler error` / `PLEASE submit a bug report`

**需求**：判定顺序必须是
`TIMEOUT` → `UNSUPPORTED_STD` → `ICE` → `ENV_BROKEN` → 其余。
原因：ICE 的 stderr 里通常**也**含普通 error 行，先判 `COMPILE_ERROR` 会把它吞掉。

> ⚠️ **实现前必须补一次实测**：本机现有编译器上能否稳定复现一个 ICE，
> 用哪个用例，退出码到底是不是 4。表里写的是经验值，未在本机验证。

### 2.5 `ENV_BROKEN` 是必须有的分类

**【实测依据】** 本机**存在**这种情况，而且占了 3/8 个 clang 条目：

```
$ /usr/local/bin/clang++ -std=c++17 hello.cc
hello.cc:1:10: fatal error: 'iostream' file not found
```

如果 runner 把它记成 `COMPILE_ERROR`，矩阵会立刻出现「clang-12/13/14 全都拒绝标准
iostream 程序」这种荒谬结论 —— 而根因是**缺 `libstdc++-12-dev` 的头目录**，
不是编译器行为。这条差别决定了一次判定是「缺陷」还是「环境没配好」。

判据（实测确认过的特征）：stderr 含 `fatal error:` 且含 `file not found`
（clang）/ `No such file or directory` 且涉及系统头（gcc）；
以及链接期 `cannot find -lstdc++`。

---

## 3. 环境项：`LD_LIBRARY_PATH` 是唯一特殊环境项吗？

**不是。** 这是本文要明确回答的问题，答案是**两类的、且方向相反**。

### 3.1 实测到的两类环境项

| # | 环境项 | 影响阶段 | 谁需要 | 症状（实测） |
|---|---|---|---|---|
| A | **运行期动态库搜索路径** | **运行**（编译、链接全绿，跑起来才炸） | 本机源码构建的 **GCC 16.2.0** | `/lib/x86_64-linux-gnu/libstdc++.so.6: version 'GLIBCXX_3.4.32' not found`，`rc=1` |
| B | **编译期 C++ 头/库搜索路径** | **编译**（链接都到不了） | 本机 `/usr/local/bin/clang-12/13/14` | `fatal error: 'iostream' file not found` |

### 3.2 A：`LD_LIBRARY_PATH`（运行期）

**【实测依据】**

```bash
$ strings /usr/lib/x86_64-linux-gnu/libstdc++.so.6 | grep -oE 'GLIBCXX_3\.[0-9.]+' | sort -uV | tail -1
GLIBCXX_3.4.30                       # 系统库最高只到 3.4.30
$ strings /mnt/sda1/gccdev/install/lib64/libstdc++.so.6 | grep -oE 'GLIBCXX_3\.[0-9.]+' | sort -uV | tail -1
GLIBCXX_3.4.36                       # 自建库到 3.4.36
```

**【实测依据】三种解都能跑通（rc=0）**：

| 手段 | 生效阶段 | 是否依赖调用者环境 | 推荐度 |
|---|---|---|---|
| `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64` | 运行期 | **是**（谁忘了导出就炸） | 交互用 |
| `-Wl,-rpath,/mnt/sda1/gccdev/install/lib64` | 链接期写进 ELF | **否** | **runner 首选** |
| `-static-libstdc++` | 链接期 | 否，但产物变大、且失去共享语义 | 特殊场景 |

**需求**：runner 的 entry 里 `env` 用**具名字典**，不用裸字符串列表：

```yaml
env:
  LD_LIBRARY_PATH: "/mnt/sda1/gccdev/install/lib64"
  # 或者更稳的等价写法（写进 flags，不依赖环境）：
flags:
  cxx_link: ["-Wl,-rpath,/mnt/sda1/gccdev/install/lib64"]
```

并规定：**`LD_LIBRARY_PATH` 只注入子进程，绝不污染 runner 自身**。
理由：一个 entry 的库路径泄漏到另一个 entry 的子进程，会造出「A 能跑 B 也能跑、
但其实是用 A 的库跑的」这种最难查的假结论。

### 3.3 B：编译期头/库路径（clang 的家）

**【实测依据】** 原因已定位到根：clang 选中的 GCC 安装是
`/usr/lib/gcc/x86_64-linux-gnu/12`，于是去 `/usr/include/c++/12` 找头 —— 该目录不存在。

**【实测依据】** 两种补法都验证过：

```bash
# 补法 A —— 显式开关
-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
-L/usr/lib/gcc/x86_64-linux-gnu/11

# 补法 B —— 只用环境变量，不加任何开关（实测同样 rc=0）
CPLUS_INCLUDE_PATH=/usr/include/c++/11:/usr/include/x86_64-linux-gnu/c++/11 \
LIBRARY_PATH=/usr/lib/gcc/x86_64-linux-gnu/11
```

**【实测依据】走不通的路，别实现**：
`--gcc-toolchain=/usr`、`--gcc-toolchain=/usr/lib/gcc`、
`--gcc-toolchain=/usr/lib/gcc/x86_64-linux-gnu` **全部 FAIL**；
clang-13 上 `--gcc-install-dir=…` 直接 `unsupported option`。

**需求**：entry 的 `env` 要能同时表达**编译期**和**运行期**两类，字段分开：

```yaml
env:
  compile:
    CPLUS_INCLUDE_PATH: "/usr/include/c++/11:/usr/include/x86_64-linux-gnu/c++/11"
    LIBRARY_PATH:       "/usr/lib/gcc/x86_64-linux-gnu/11"
  run:
    LD_LIBRARY_PATH:    ""
flags:
  cxx_compile: ["-nostdinc++","-isystem","/usr/include/c++/11","-isystem","/usr/include/x86_64-linux-gnu/c++/11"]
  cxx_link:    ["-L/usr/lib/gcc/x86_64-linux-gnu/11"]
```

### 3.4 回答题面：「`LD_LIBRARY_PATH` 是不是唯一特殊环境项？」

**不是。至少两类，而且必须分开建模**：

1. **`LD_LIBRARY_PATH`（或等价 rpath）** —— **运行期**、只有**源码构建**的编译器需要。
   在本机它只对 GCC 16.2.0 必需，且**可以用 rpath 消除对环境变量的依赖**，
   所以它甚至不是「必须靠环境变量」的那一个。
2. **`CPLUS_INCLUDE_PATH` + `LIBRARY_PATH`** —— **编译期**、本机三个 clang 需要。
   它比 `LD_LIBRARY_PATH` 更危险：症状长得像「编译器拒绝正确代码」，
   如果不单列一类，会直接产生假缺陷（§2.5）。

还有第三类，虽然本次没遇到但必须在 schema 里留位：
3. **`PATH` / `-B` / `--sysroot`** —— 当两套工具链混用时决定 `cc1`/`as`/`ld` 用谁的。
   本机已经具备触发条件（一个 box 上有 5 个 GCC 安装目录 + 3 个 clang），
   `gcc-7/9/12` 驱动层认 `-std=c++17` 却找不到自己的 `cc1plus`，就是这条的雏形。

---

## 4. 「分歧」的输出要求

runner 跑 N 个版本，产出必须能直接回答「哪个版本和多数派不一样」。

**需求**：

1. **多数派基线**：对同一用例，把 `outcome` + 规范化后的诊断（error code 集合，
   不含行号）做多数投票，标出少数派。
2. **归一化**：路径、临时目录、PID、`-std=` 的具体拼写（`c++20` 与 `c++2a` 在一个
   版本里等价，见下）必须先抹掉，否则全是假分歧。
   **【实测依据】**：`-std=c++20` 与 `-std=c++2a` 在 gcc-11 / clang-13 上给同一个
   `__cplusplus`（gcc-11 两者都 `202002L`；clang-13 两者都 `202002L`），
   `c++23`/`c++2b` 同理（gcc-11 两者 `202100L`）。**别名不是分歧**。
3. **`UNSUPPORTED_STD` 不参与多数投票**：它表示「这一列没覆盖到」，
   不是「这一列不同意」。把它算进分歧会立刻造出「clang-13 是全矩阵唯一的异类」。
4. 每个分歧附上：`entry.id`、`outcome`、诊断首行、**以及当时的完整 flags/env**。
   没有 flags 的分歧无法复核。

---

## 5. 最小验收（实现任务 `01a24854-b1c0` 用）

1. 能列出本机全部 8 个 entry，其中 `gcc-7/9/12` 标 `cxx_frontend: absent`，
   且它们在 C++ 矩阵里不产生 `COMPILE_ERROR`（应为「不适用」）。
2. 对同一段 `#include <iostream>` 程序，`clang-13` 必须复现
   `ENV_BROKEN`（裸跑）与 `OK`（带 §3.3 的 flags/env）两种结果，
   **且两种都必须是可解释的，不能一种盖掉另一种**。
3. 对 `-std=c++26`：`gcc-11` → `UNSUPPORTED_STD`，`g++ 16.2.0` → `OK`。
   两者**都不能**报 `COMPILE_ERROR`。
4. `g++ 16.2.0` 的 hello world：不带 `LD_LIBRARY_PATH`/rpath → `RUNTIME_ERROR`；
   带上 → `OK`。
5. 输出里每个判定都能回溯到 §1.2 的 entry 字段与实际命令行。

---

## 6. 明确不在本需求范围

- **不做网络服务**（godbolt 是比喻，不是要一个 Web 编译器）。
- **不做代码执行沙箱**：`RUNTIME_ERROR` 只是一个结果，不承诺隔离恶意代码。
  真要做沙箱是另一个任务（本机已有 `gopi tool sandbox`）。
- **不替 `01a2484c-dcad` 决定要不要编源码**：两者互补，见
  `findings/compiler-inventory.md` §5.1。
