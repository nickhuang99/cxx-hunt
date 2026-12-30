# 19-emplace-generic — emplace (generic) — 支持

**Feature**: emplace (generic)  
**cppreference page**: emplace  
**Standard**: N3337 23.5.4 / cppreference cpp/container/set/emplace  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
emplace 泛化到 unordered_map/unordered_set：变参原地构造、重复键保留旧值。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 unordered_map emplace 成功/重复及 unordered_set emplace(3,'z')；三方 md5 94931c36f3f9 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
