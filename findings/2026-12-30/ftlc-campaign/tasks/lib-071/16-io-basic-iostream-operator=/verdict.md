# 16-io-basic-iostream-operator= — DIFF

**Feature**: std::basic_iostream::operator=
**Page**: io/basic iostream/operator=

## 为什么看这页（why）
C++11 protected move assignment of basic_iostream via stringstream derived

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_iostream/operator=.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 1 | 1 | 0 | gcc=None clang=None ftlc=0 | gcc='' ftlc='ok=1\n' |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='ok=1\n'）→ DIFF，见 dedup-search.txt / issue-draft.md
- repro_user_class.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=1（ftlc run=None）

**Verdict: DIFF** — case 直接 DIFF：gcc/clang 拒（protected 成员经 base-typed 对象访问，[class.protected]）、ftlc 接受(0 并运行 ok=1) → 同 istream/operator= 候选（同一 [class.protected] 缺陷面），见其 issue-draft.md

ISO/cppreference：C++11 [class.protected]/1; cppreference io/basic_iostream/operator= (protected member)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
