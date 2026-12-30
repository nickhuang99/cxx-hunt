# 13-execution-policy-types — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::execution::sequenced_policy 等三种策略类型`
- paper: P0024R2，ISO [execpol.type]
- why: P0024R2 定义三个空标签类类型；is_execution_policy 对它们为 true，算法按类型重载。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/execution_policy_tag_t.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
三种类型两两互异（is_same 全 0）、is_execution_policy 全 1。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 44645be97459 一致（三类型互异、trait 全 1）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 44645be97459 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
