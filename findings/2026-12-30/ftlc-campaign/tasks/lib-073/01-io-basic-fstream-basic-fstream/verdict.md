# 01-io-basic-fstream-basic-fstream — 支持

**Feature**: std::basic_fstream::basic_fstream
**Page**: io/basic fstream/basic fstream

## 为什么看这页（why）
C++11 constructors: default, filename+mode (in|out), move

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_fstream/basic_fstream.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 1a8ece40265d |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 1a8ece40265d）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
