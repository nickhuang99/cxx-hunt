# 12-io-basic-istream-operator= — DIFF

**Feature**: std::basic_istream::operator=
**Page**: io/basic istream/operator=

## 为什么看这页（why）
C++11 protected move assignment: move assign through a derived streambuf-owning stream (istringstream)

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istream/operator=.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 1 | 1 | 0 | gcc=None clang=None ftlc=0 | gcc='' ftlc='ok=1\n' |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='ok=1\n'）→ DIFF，见 dedup-search.txt / issue-draft.md
- repro_user_class.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=1（ftlc run=None）

**Verdict: DIFF** — case 直接 DIFF：gcc/clang 拒（protected 成员只能经派生类对象访问，[class.protected]）、ftlc 接受(0 并运行 ok=1) → 与 #1516（嵌入式库类访问检查被跳过）关联但不同面：用户类同样复现 → 新候选 issue-draft.md

ISO/cppreference：C++11 [class.protected]/1 (N3337 11.4/1); cppreference io/basic_istream/operator= (protected member)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
