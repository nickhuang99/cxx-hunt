# 06-inclusive-scan — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::inclusive_scan`
- paper: P0024R2，ISO [inclusive.scan]
- why: P0024R2 增加可并行的前缀和 inclusive_scan（可带初值与自定义二元运算），partial_sum 仅顺序。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/inclusive_scan.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
默认 plus、带 init 5、非交换 minus、string（非算术类型）连接。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 bfe19629ec4b 一致（默认 plus、带初值 5、自定义 minus、string 连接）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 bfe19629ec4b 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
