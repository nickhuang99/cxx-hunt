# 18-execution-policy-objects-usage — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::execution::seq/par/par_unseq/unseq 传入 sort/for_each/reduce/inclusive_scan`
- paper: P0024R2 (+P1001R2 unseq)，ISO [execpol]
- why: 策略对象传给标准算法 overload，语义为允许并行执行；无 TBB 时 libstdc++ 退化为串行。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/execution_policy_tag.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
seq/par/par_unseq/unseq 分别传入 sort、for_each、reduce、inclusive_scan。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 36bd485ba899 一致（sort(par)、for_each(seq/par_unseq/unseq)、reduce(seq)、inclusive_scan(seq)）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 36bd485ba899 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
