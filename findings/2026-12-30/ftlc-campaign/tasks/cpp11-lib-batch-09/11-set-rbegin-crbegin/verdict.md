# 11-set-rbegin-crbegin — set::rbegin / set::crbegin — 支持

**Feature**: set::rbegin / set::crbegin  
**cppreference page**: set::rbeginset::crbegin  
**Standard**: N3337 23.2.4 / cppreference cpp/container/set/rbegin  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 反向迭代器 rbegin/crbegin，逆序遍历有序容器无需手工 --it。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 rbegin/crbegin 类型与相等、逆序数字拼接、const 容器、std::next(rbegin)；三方 md5 f32bd83934e8 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
