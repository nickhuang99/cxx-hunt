# p1147r1-print-volatile — Printing volatile T* (P1147R1)

**判定：支持**

- **规范**：cppreference `io/basic_ostream/operator_ltlt.html`（本地 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/operator_ltlt.html）；提案 P1147R1。
- **为什么引入**：C++20 前 `operator<<` 对 `volatile T*` 被删除（P1147R1 恢复），让 volatile 指针可直接流输出。
- **正例**：case.cpp：`std::ostringstream << volatile int*` 与 `volatile void*`，`*vp` 解引用读 7；三方 cc=0、run_rc=0、md5 e58f63c2fba508e98811484244946880 一致（'hexish=1 two=1 deref=7'）。
- **边界/负例**：附加探针（不进本目录）：`std::format("{}", volatile int*)` 三方都拒（std::formatter 无 volatile 指针特化，非本特性范围）→ 与 P1147R1 无关，不入判定。
- **FTM**：无对应 __cpp_lib 宏（libstdc++ 也没定义；不是 FTM 类）。
- **结论**：支持 — 正例三方一致且输出相同。
