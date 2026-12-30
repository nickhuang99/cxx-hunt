# 20-owner-less — 支持

**Feature**: std::owner_less
**Paper / std**: C++17: default template arg T=void + owner_less<void> (P0185R1?)

## 为什么引入（why）
按所有权（而非指针值）比较 shared_ptr/weak_ptr 的混合类型函数对象，关联容器谓词。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 fe84bf8584a0 |

**Verdict: 支持** — 三方一致（owner_less<> 默认模板实参、混合比较、别名指针等价、弱键 map）。
