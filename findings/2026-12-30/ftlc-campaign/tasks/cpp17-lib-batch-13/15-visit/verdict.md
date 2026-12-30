# 15-visit — DIFF

**Feature**: utility/variant/visit2 (utility/variant/visit2)
**Paper**: P0088R3

## 为什么引入（why）
P0088R3：std::visit 对一个或多个 variant 的组合替代分支做访问（含泛型 lambda、overload set、显式返回类型 C++20）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant/visit2.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 69369e381103 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_var_member_visit.cpp | 1 | 1 | 0 | DIFF |
| probe_visit_r.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致；repro_min/probe_var_member_visit（variant::visit 成员，C++26 P2637R3）与 probe_visit_r（std::visit<R>，C++20 P0655R1）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失（同族 #1365/#1371/#1373）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / probe_*.cpp / dedup-search.txt / issue-draft.md。
