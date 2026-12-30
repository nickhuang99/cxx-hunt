# 15-io-basic-ostream-~basic-ostream — 支持

**Feature**: std::basic_ostream::~basic_ostream
**Page**: io/basic ostream/~basic ostream

## 为什么看这页（why）
destructor; sentry-like output still flushed

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/~basic_ostream.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 938bb0765d96 |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 938bb0765d96）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
