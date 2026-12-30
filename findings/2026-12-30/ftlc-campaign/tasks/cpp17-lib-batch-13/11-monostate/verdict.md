# 11-monostate — DIFF

**Feature**: utility/variant/monostate (utility/variant/monostate)
**Paper**: P0088R3

## 为什么引入（why）
P0088R3：std::monostate 空占位类型，使非默认构造的 variant 也能默认构造。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant/monostate.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 b3df1c843acd |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_mono_spaceship.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致；repro_min/probe_mono_spaceship（monostate operator<=>，C++20）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失（同族 #1365/#1371/#1373）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / probe_*.cpp / dedup-search.txt / issue-draft.md。
