# 14-for-each-n — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::for_each_n`
- paper: P0024R2，ISO [alg.foreach]
- why: P0024R2 增加 for_each_n：对首 n 个元素应用函数并返回尾后迭代器；n==0 为 no-op。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/for_each_n.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
execution::seq 重载取前 3 元素乘 10（返回尾迭代器）、n=0 no-op、cbegin const 迭代求和。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 4c25d4d27711 一致（execution::seq n=3 乘 10、n=0 不动、cbegin const 迭代求和）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 4c25d4d27711 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
