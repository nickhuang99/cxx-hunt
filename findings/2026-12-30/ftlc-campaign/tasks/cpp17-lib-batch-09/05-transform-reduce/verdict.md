# 05-transform-reduce — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::transform_reduce`
- paper: P0024R2，ISO [transform.reduce]
- why: P0024R2 增加融合 map+reduce 的 transform_reduce（一元变换+二元归约、二元变换双区间内积两种重载），可重排并行。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/transform_reduce.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
一元变换 x*x + plus、二元变换双区间 multiplies+plus、无变换的 dot 重载。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 0daebb4f028f 一致（unary 平方和 55、binary multiplies+plus 32、dot 32）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 0daebb4f028f 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
