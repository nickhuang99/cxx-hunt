# 07-exclusive-scan — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::exclusive_scan`
- paper: P0024R2，ISO [exclusive.scan]
- why: P0024R2 增加 exclusive_scan：第 i 个输出为前 i 个元素的广义和（首元素为 init），可并行。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/exclusive_scan.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
init 0 / 100、非交换 multiplies、string init 为 'z'、空区间不写输出。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 567146abde05 一致（init 0/100、multiplies、string、空区间不写输出）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 567146abde05 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
