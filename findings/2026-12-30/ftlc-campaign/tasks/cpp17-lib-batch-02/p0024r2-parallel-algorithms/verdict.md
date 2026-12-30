# p0024r2-parallel-algorithms — 支持

**判定：支持**

- **规范**：P0024R2；cppreference algorithm/execution_policy_tag.html、algorithm.html；ISO [execpol]、[algorithms.parallel]。
- **为什么引入**：C++17 为 ~70 个算法加 execution policy 重载，使标准库能利用并行硬件；P0024R2 同时引入 std::reduce/transform_reduce/inclusive_scan。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_parallel_algorithm=201603L、__cpp_lib_execution=201902L 三方相同；par/par_unseq 在 gcc/clang 走 TBB 或串行 fallback，输出与 ftlc 逐字节一致
- **判定：支持**。
