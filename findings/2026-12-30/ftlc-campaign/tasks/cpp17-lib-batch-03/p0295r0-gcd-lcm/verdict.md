# P0295R0 — std::gcd / std::lcm

## 判定
**DIFF**（候选取板 → 查重命中 known #1046，no new issue）

## 为什么引入（[why]）
C++17 之前 `std::gcd/lcm` 不在标准库（要自己写欧几里得/用 boost）；P0295R0 加入 `std::gcd`/`std::lcm`，要求 `M`/`N` 是整数类型且**不得为（cv 限定的）bool**，否则程序 ill-formed（[numeric.ops.gcd]/[numeric.ops.lcm] 第 1 段）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/gcd.html`、`lcm.html`（"If either M or N is not an integer type, or if either is (possibly cv-qualified) bool, the program is ill-formed."）。

## 用例
- `case.cpp`（正例，三方一致）：`gcd(12,18)=6`、`lcm(4,6)=12`；负数 `gcd(-12,18)=6`、`lcm(-4,6)=12`；`gcd(0,5)=5`、`gcd(0,0)=0`；`lcm(0,5)=0`；`std::common_type` 类型（`gcd(12,18L)` → long；`lcm(4,6u)` → unsigned）；unsigned / long long；`constexpr` 常量表达式；`gcd(-7,0)=7`、`gcd(0,-7)=7`。
- `repro_gcd_bool.cpp`（**最小负例**，DIFF 来源）：`std::gcd(true,false)` 与 `std::lcm(true,true)`。

## 实测（-std=c++17 -O0）
`case.cpp`：
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | eee3fd0d85d1 |
| clang 23.1.7 | 0/0 | eee3fd0d85d1 |
| ftlc 0.5.5 | 0/0 | eee3fd0d85d1 |

stdout：`6 12\n6 12\n5 0\n0 1\n6\n6 42\n25 300\n0 7 7\n` 三方一致。

`repro_gcd_bool.cpp`：
| 编译器 | cc | 输出/诊断 |
|---|---|---|
| gcc 16.2.0 | **1** | `static assertion failed: std::gcd arguments must not be bool` |
| clang 23.1.7 | **1** | `static assertion failed: std::gcd arguments must not be bool` |
| ftlc 0.5.5 | **0** | 运行输出 `1\n1\n`（静默接受 ill-formed 程序） |

## 根因（源码）
ftlc 内嵌库 `src/rt/prelude/algorithm.hpp:859-874`（snapshot 04df8fc49ed8）：`template <class M, class N> gcd(M m, N n)` 与 `lcm` 对 M/N 没有任何 `is_integral` / 非 bool 的约束或 `static_assert`，直接用 `decltype(true ? M() : N())` 做 `%`。同样接受枚举类型（`std::gcd(E1,E1)` 也 ftlc=0 而 gcc/clang=1）。

## 查重
GitHub issue search `repo:rysana-os/ftlc "gcd bool"` → 命中 **#1046**（open，`C++23: five numeric and charconv APIs accept unsupported argument types`），其 §1–2 逐字覆盖 `std::gcd(true,false)` / `std::lcm(true,true)` 的同一根因与同一源码行。
→ **known #1046, no new issue**。详见 `dedup-search.txt` / `issue-draft.md`。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
