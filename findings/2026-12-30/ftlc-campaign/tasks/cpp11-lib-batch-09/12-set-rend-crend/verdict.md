# 12-set-rend-crend — set::rend / set::crend — 支持

**Feature**: set::rend / set::crend  
**cppreference page**: set::rendset::crend  
**Standard**: N3337 23.2.4 / cppreference cpp/container/set/rend  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 反向迭代器哨兵 rend/crend，与 rbegin 构成逆序区间。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 rend==crend、逆序计数、--rend、空 set rbegin==rend；三方 md5 c276ac69cacf 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
