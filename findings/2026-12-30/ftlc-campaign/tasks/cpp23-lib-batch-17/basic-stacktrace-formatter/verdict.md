# basic-stacktrace-formatter — 判定: DIFF

**特性**：std::formatter<std::basic_stacktrace> (P0881R7+P2693R1) | **page**：`utility/basic stacktrace/formatter`
**为什么引入**：std::format support for std::basic_stacktrace (as if copying std::to_string(s))
**引用**：cppreference 本地镜像 `en/cpp/utility/basic_stacktrace/formatter.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0881R7+P2693R1)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d1d6532efe208a78bb4ae2eb1688c1f9 | `same_as_to_string=1 nonempty=1~` |
| clang 23.1.7 | 0 | 0 | d1d6532efe208a78bb4ae2eb1688c1f9 | `same_as_to_string=1 nonempty=1~` |
| ftlc 0.5.5 | 1 | NR | none | `` |

- ftlc_err: `/home/nick/workspace/01a2c644-674a-76a0-86fe-0a9bfba6062e/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-17/basic-stacktrace-formatter/case.cpp:8:19: error: incomplete type 'std::tuple_size<s`

## 判定依据（DIFF — known #1251）
- gcc/clang cc=0，`std::format("{}", st) == std::to_string(st)` 且非空；ftlc cc=1：`error: incomplete type 'std::tuple_size<std::stacktrace_entry>'`（formatter 走 tuple/compd 路径，没有 formatter<basic_stacktrace> 特化）。
- 与 **known #1251**（2026-12-30 HP 已提：P2693R1 std::format of std::stacktrace fails to compile）同根因，**no new issue**。
- 另见 known #1239：ftlc `<stacktrace>` 运行期是空壳（current() 返回空），即使可编也得不到非空输出。
