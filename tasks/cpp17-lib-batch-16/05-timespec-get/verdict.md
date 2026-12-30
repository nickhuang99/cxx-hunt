# 05-timespec-get — 支持

**Feature**: std::timespec_get
**Paper / std**: P0063R3 / C11 7.27.2.5 (C++17)

## 为什么引入（why）
C++17 引入 C11 的 timespec_get/TIME_UTC，使 C++ 能可移植地取亚秒级墙上时钟。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 fbc39fe918f6（TIME_UTC 成功返回、tv_nsec 在 [0,1e9)、非法 base 返回 0） |

**Verdict: 支持** — 三方一致；边界 base=0 返回 0 一致。
