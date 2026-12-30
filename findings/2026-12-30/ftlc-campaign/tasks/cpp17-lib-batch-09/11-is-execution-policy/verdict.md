# 11-is-execution-policy — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::is_execution_policy`
- paper: P0024R2，ISO [execpol.type]
- why: P0024R2 引入 is_execution_policy trait，供算法重载区分 execution policy 实参（SFINAE 友好）。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/is_execution_policy.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
三种 policy=1、int=0、const 限定 policy=0（trait 不剥 cv）。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 f168e5c29f24 一致（seq/par/par_unseq=1、int=0、const 限定=0）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 f168e5c29f24 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
