# 04-reduce — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::reduce`
- paper: P0024R2，ISO [reduce]
- why: P0024R2 为算法引入 execution policy 重载并在 <numeric> 增加可重排的 reduce（无顺序要求，可并行；accumulate 保序）。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/reduce.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
默认重载（无 init，首元素初始化）、init+plus、init+minus（非交换）、double 求和、空区间带 init=42。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 15eb892016e9 一致（reduce 默认/init+plus/init+minus、double、empty 带初值 42）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 15eb892016e9 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
