# 12-multimap-swap — 支持

**Feature**: multimap::swap  (container/multimap/swap)
**Paper**: C++11 [container.requirements]

## 为什么引入（why）
C++11 swap：O(1) 互换内容（C++17 起 noexcept），迭代器/引用随元素转移，Compare 一并互换。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/swap.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 3a01870266a8（成员 swap、noexcept、key_comp 互换、迭代器随元素转移、std::swap）。
neg1.cpp（不同 Compare 类型 swap）三方全拒（1/1/1）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 3a01870266a8 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 同 md5 3a01870266a8；neg1 三方全拒(1/1/1)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
