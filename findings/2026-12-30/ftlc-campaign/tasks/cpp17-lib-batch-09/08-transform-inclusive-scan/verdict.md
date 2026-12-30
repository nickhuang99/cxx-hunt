# 08-transform-inclusive-scan — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::transform_inclusive_scan`
- paper: P0024R2，ISO [transform.inclusive.scan]
- why: P0024R2 增加融合一元变换与 inclusive prefix scan 的 transform_inclusive_scan（可选 init）。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/transform_inclusive_scan.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
无 init x*2、带 init 100 x*3。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 80a0395bf3f9 一致（x*2、x*3 带 init 100）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 80a0395bf3f9 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
