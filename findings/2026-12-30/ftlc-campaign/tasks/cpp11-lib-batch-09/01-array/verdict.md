# 01-array — array — 支持

**Feature**: array  
**cppreference page**: std::array  
**Standard**: N3337 23.3.2 / cppreference cpp/container/array  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 定长聚合数组：无堆分配、零开销，为内置数组补齐 size/begin/at/fill/swap 等迭代器友好接口。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 正例覆盖 aggregate 初始化、fill、sort(begin,end)、swap、at、空 array；三方输出逐字节一致（md5 35d829abddc0）；FTM 宏差属 known #701 未计。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
