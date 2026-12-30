# p1001r2-execution-unseq — std::execution::unseq (P1001R2)

**判定：支持**

- **规范**：cppreference `algorithm/execution_policy_tag_t.html`（unsequenced_policy）、`algorithm/reduce.html`；ISO `[execpol.unseq]`；P1001R2。
- **为什么引入**：给算法执行策略补上 unsequenced（单线程 SIMD 向量化）策略，与 seq/par/par_unseq 并列。
- **正例**：case.cpp：`std::reduce(std::execution::unseq, v.begin(), v.end(), 0)` 与 `std::for_each(std::execution::unseq, ...)`；结果与顺序版本一致；三方 cc=0 run_rc=0，stdout md5 927139a7a6cb6c97524c44c86ddd751d 一致（`s=1000 total=2000`）。
- **边界/负例**：1000 个元素全 1 求和/自增，结果确定性。
- **FTM**：`__cpp_lib_execution` 三方同为 201902L。
- **结论**：支持。
