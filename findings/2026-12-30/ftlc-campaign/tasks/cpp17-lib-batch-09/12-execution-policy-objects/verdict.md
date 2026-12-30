# 12-execution-policy-objects — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::execution::seq/par/par_unseq/unseq`
- paper: P0024R2 (+P1001R2 unseq)，ISO [execpol]
- why: P0024R2 定义全局 constexpr 策略对象 seq/par/par_unseq 供算法实参（unseq 是 C++20 P1001R2；本机三方 libstdc++ 均提供）。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/execution_policy_tag.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
decltype(execution::seq) 为 const sequenced_policy（等 4 个对象类型核查）。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 0aabaf79675c 一致（decltype(seq)=const sequenced_policy 等 4 个均 1）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 0aabaf79675c 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
