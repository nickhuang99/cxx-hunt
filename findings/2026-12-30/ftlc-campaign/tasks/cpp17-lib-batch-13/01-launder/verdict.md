# 01-launder — DIFF

**Feature**: utility/launder (utility/launder)
**Paper**: P0137R1

## 为什么引入（why）
P0137R1：对象模型收紧（CWG 1776/1776 别名），安置 new 复用存储后必须 std::launder 才能得到指向新对象的指针（[ptr.launder]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/launder.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 9d4dea659f9e |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_launder_void.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致；repro_min/probe_launder_void（std::launder(void*)）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 已知 #1552（std::launder accepts prohibited void and function types），不报新 issue

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / probe_*.cpp / dedup-search.txt / issue-draft.md。
