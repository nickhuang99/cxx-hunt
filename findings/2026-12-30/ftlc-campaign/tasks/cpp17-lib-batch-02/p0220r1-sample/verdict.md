# p0220r1-sample — 支持

**判定：支持**

- **规范**：P0220R1；cppreference algorithm/sample.html；ISO [alg.random.sample]。
- **为什么引入**：C++17 前无标准的水塘抽样；P0220R1 提供 sample，对 ForwardIterator 总体用 reservoir、对 RandomAccessIterator 总体用顺序选择。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_sample=201603L 三方相同
- **判定：支持**。
