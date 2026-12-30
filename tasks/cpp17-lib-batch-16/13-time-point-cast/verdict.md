# 13-time-point-cast — DIFF

**Feature**: std::chrono::time_point_cast
**Paper / std**: C++17 constexpr 化

## 为什么引入（why）
time_point_cast 把 time_point 截断到另一 duration；C++17 起 constexpr。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 cf01736289a4（含 constexpr） |
| probe_constraint.cpp | 0 | 0 | 0 | gcc/clang `tcast_int_valid=0`；ftlc `tcast_int_valid=1` |

**Verdict: DIFF** — case 正例三方一致；probe_constraint/repro_min 探针 `time_point_cast<int>(time_point)` 在 gcc/clang 不参与重载（detection false）、ftlc 为 true → 缺 ToDuration 约束（chrono.hpp:411），查重无同名 issue（兄弟 #1044/#1142）→ DIFF，候选新 issue。

最小复现/查重/issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。
