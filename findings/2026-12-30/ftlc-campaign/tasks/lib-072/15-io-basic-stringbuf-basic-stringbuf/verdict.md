# 15-io-basic-stringbuf-basic-stringbuf — 支持

**Feature**: std::basic_stringbuf::basic_stringbuf
**Page**: io/basic stringbuf/basic stringbuf

## 为什么看这页（why）
C++11 constructors: default, (ios_base::openmode), (const string&, mode)

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf/basic_stringbuf.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 28f621d97c3b |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 28f621d97c3b）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
