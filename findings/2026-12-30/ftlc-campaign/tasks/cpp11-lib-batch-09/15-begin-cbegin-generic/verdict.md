# 15-begin-cbegin-generic — begin / cbegin (generic) — 支持

**Feature**: begin / cbegin (generic)  
**cppreference page**: begincbegin  
**Standard**: N3337 23.2.1/23.5.6 / cppreference cpp/container/set/begin  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
同一 cbegin 机制覆盖 unordered_set/multiset 等 C++11 容器（裸名条目与 set:: 变式为同一特性）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 unordered_set begin/cbegin 类型 static_assert、multiset begin/cbegin、const set begin；三方 md5 25b0afd50f6e 一致。C++20 contains 泄漏探针见 03-unordered-set/probe_contains.cpp（同根因，不重复列）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
