# 13-stack-formatter — DIFF

**Feature**: formatter  (container/stack/formatter)
**Paper**: P2286R8

## 为什么引入（why）
P2286R8 (C++23) 给容器适配器（queue/stack/priority_queue）补 std::formatter / std::formattable；std::format 本体是 C++20 P0645R10。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/formatter.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 32e686c1f0a3（-std=c++17 下 stack 的合法子集：push/top/size）。

反例/越界探针：
- probe_stack_format.cpp：`std::format("{}", std::stack)`（C++23 P2286R8）在 -std=c++17 下三方皆拒（1/1/1；ftlc 报 incomplete type std::tuple_size<std::stack<...>>）→ c++17 下符合。注：C++23 下 formatter<stack> 缺失是 known #1400。
- probe_format17.cpp / repro_min.cpp：`std::format("{}", 42)`（std::format 本体是 C++20 P0645R10）在 -std=c++17 下 gcc/clang 拒（1/1，`'format' is not a member of 'std'`），ftlc 接受（0，run=0，stdout `[42]`）→ <format>/std::format 在 -std=c++17 下可见，新候选，见 dedup-search.txt / issue-draft.md。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 32e686c1f0a3 |
| probe_format17.cpp | 1 | 1 | 0 | DIFF |
| probe_stack_format.cpp | 1 | 1 | 1 | same(拒) |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 32e686c1f0a3；C++17 合法子集 stack 操作)；probe_stack_format（C++23 formatter<stack>）三方在 c++17 皆拒(1/1/1)；probe_format17/repro_min（std::format 本体，C++20）gcc/clang 拒(1/1)、ftlc 接受(0 并输出 [42]) → 新候选（查重 0）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
