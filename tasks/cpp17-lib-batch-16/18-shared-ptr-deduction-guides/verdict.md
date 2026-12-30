# 18-shared-ptr-deduction-guides — 支持

**Feature**: deduction guides for std::shared_ptr
**Paper / std**: P0433R2 (C++17)

## 为什么引入（why）
CTAD 对 weak_ptr/unique_ptr 源补显式指南（隐式指南漏掉的边界）。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 0c67e7020155 |

**Verdict: 支持** — 三方一致（weak_ptr 源、unique_ptr 源、unique_ptr<int[]> 源）。
