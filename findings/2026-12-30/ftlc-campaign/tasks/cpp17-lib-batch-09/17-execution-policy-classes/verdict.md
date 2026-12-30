# 17-execution-policy-classes — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::execution::*_policy 类实例`
- paper: P0024R2 (+P1001R2 unsequenced_policy)，ISO [execpol]
- why: 各策略类为空类，用户可自行构造实例并传给算法 overload（unsequenced_policy 为 C++20 P1001R2）。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/execution_policy_tag_t.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
四种空策略类可默认构造、is_execution_policy 全 1、sizeof=1、自构造对象传给 sort/for_each。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 397201d2a65d 一致（trait 1111、sizeof=1,1、自构造 p1/p2 传给 sort/for_each 得 s=6）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 397201d2a65d 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
