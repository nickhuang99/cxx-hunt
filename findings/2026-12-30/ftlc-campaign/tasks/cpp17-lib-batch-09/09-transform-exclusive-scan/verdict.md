# 09-transform-exclusive-scan — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::transform_exclusive_scan`
- paper: P0024R2，ISO [transform.exclusive.scan]
- why: P0024R2 增加融合一元变换与 exclusive prefix scan 的 transform_exclusive_scan，首个输出为 init。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/transform_exclusive_scan.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
x*2 init 0、x*10 init 1（首输出即 init）。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 ee27bfd8e38e 一致（x*2 init 0、x*10 init 1）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 ee27bfd8e38e 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
