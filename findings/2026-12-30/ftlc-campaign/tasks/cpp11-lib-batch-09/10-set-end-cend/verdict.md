# 10-set-end-cend — set::end / set::cend — 支持

**Feature**: set::end / set::cend  
**cppreference page**: set::endset::cend  
**Standard**: N3337 23.2.4 / cppreference cpp/container/set/end  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 end/cend 哨兵，用于 find 失败比较、循环终止与 distance。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 end==cend、find miss、--end、distance；三方 md5 1ff31e6709a6 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
