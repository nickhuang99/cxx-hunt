# 15-unordered-map-swap — 支持

**Feature**: unordered_map::swap  (container/unordered map/swap)
**Paper**: C++11 [unord.req]

## 为什么引入（why）
C++11 swap：O(1)，迭代器跟随元素，Hash/KeyEqual 一并互换；C++17 起 noexcept。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/swap.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 acb0ebd12723（成员 swap、迭代器/引用随元素、hash_function 互换、noexcept、std::swap）。
neg1.cpp（不同 Hash 类型）三方全拒（1/1/1）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 acb0ebd12723 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 同 md5 acb0ebd12723；neg1 三方全拒(1/1/1)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
