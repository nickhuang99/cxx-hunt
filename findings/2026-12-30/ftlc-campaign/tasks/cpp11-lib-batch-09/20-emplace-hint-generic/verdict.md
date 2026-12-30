# 20-emplace-hint-generic — emplace_hint (generic) — 支持

**Feature**: emplace_hint (generic)  
**cppreference page**: emplace_hint  
**Standard**: N3337 23.4.4 / cppreference cpp/container/set/emplace_hint  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
emplace_hint 泛化到 std::map/std::multiset：提示插入与重复键返回旧元素。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 map emplace_hint 三位置与重复键、multiset 重复键提示插入；三方 md5 f46254760395 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
