# 03-io-basic-istringstream-view — DIFF

**Feature**: std::basic_istringstream::view
**Page**: io/basic istringstream/view

## 为什么看这页（why）
C++20 view() of the underlying string (since C++20, P0408R7); under -std=c++11 must not exist

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istringstream/view.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 1 | 1 | 0 | gcc=None clang=None ftlc=0 | gcc='' ftlc='v=abc\n' |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='3\n'）→ DIFF，见 dedup-search.txt / issue-draft.md

**Verdict: DIFF** — case 直接 DIFF：gcc/clang 拒（std::string_view 是 C++17，-std=c++11 下 <string_view> 不存在）、ftlc 接受(0 并运行 v=abc) → 新候选 issue-draft.md（版本门缺失，同族 #1233/#1329/#1365/#1371/#1494）

ISO/cppreference：P0254R2 (<string_view>, C++17); P0408R7 (basic_istringstream::view(), C++20); cppreference io/basic_istringstream/view (since C++20)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
