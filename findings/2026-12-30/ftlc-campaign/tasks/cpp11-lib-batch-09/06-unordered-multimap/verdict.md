# 06-unordered-multimap — unordered_multimap — 支持

**Feature**: unordered_multimap  
**cppreference page**: std::unordered_multimap  
**Standard**: N3337 23.5.5 / cppreference cpp/container/unordered_multimap  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
无序多重映射：等价键可重复，equal_range 遍历同键全部元素。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖多键 insert/emplace/equal_range 求和/find+erase；三方 md5 4cb9f5aca651 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
