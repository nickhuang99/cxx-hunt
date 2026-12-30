# 14-set-emplace-hint — set::emplace_hint — 支持

**Feature**: set::emplace_hint  
**cppreference page**: set::emplace_hint  
**Standard**: N3337 23.2.4 / cppreference cpp/container/set/emplace_hint  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 带位置提示的原地构造，命中提示时均摊 O(1) 插入；返回 iterator。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖好提示 lower_bound、end 提示、坏提示仍正确插入、重复键返回已存在元素；三方 md5 ab9204e856e3 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
