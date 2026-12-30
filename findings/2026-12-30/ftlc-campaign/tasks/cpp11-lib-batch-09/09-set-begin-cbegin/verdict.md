# 09-set-begin-cbegin — set::begin / set::cbegin — 支持

**Feature**: set::begin / set::cbegin  
**cppreference page**: set::beginset::cbegin  
**Standard**: N3337 23.2.4 / cppreference cpp/container/set/begin  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 为 set 增加 const_iterator 形态 cbegin，配合 auto/range-for；begin 返回 iterator（set 有效元素 const 键）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 begin/cbegin 类型 static_assert、const 容器调用、erase(begin)、cbegin..cend 遍历；三方 md5 583f8e72aba2 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
