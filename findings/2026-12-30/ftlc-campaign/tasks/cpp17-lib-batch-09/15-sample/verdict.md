# 15-sample — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::sample`
- paper: P0220R1，ISO [alg.random.sample]
- why: P0220R1 为 <algorithm> 增加标准抽样算法（ForwardIterator 水塘抽样 / RandomAccessIterator 选择抽样），此前需自写或 Boost。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/sample.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
只检查规范保证的不变量（end 迭代器、元素来自总体且互异、n=0 不写、n>len 全取）；同种子序列不比较（ftlc documented）。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 0b60bc0c814b 一致（只检查不变量：end=4、元素在集合内且互异、n=0 不写、小样本全取）；probe_seeded_seq.cpp 种子化序列 gcc=clang 4,7,10 vs ftlc 4,8,9 属 documented 差异（differences.md: seeded sample/shuffle 值与 GCC 不同），不判 DIFF

## 判定依据
case.cpp 三方 cc=0 run=0 md5 0b60bc0c814b 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
