# p0152r1-atomic-is-always-lock-free — 支持

**判定：支持**

- **规范**：P0152R1；cppreference atomic/atomic.html；ISO [atomics.lockfree]。
- **为什么引入**：is_lock_free() 是运行期查询，无法在常量表达式/静态选择分支里用；P0152R1 加 constexpr is_always_lock_free。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_atomic_is_always_lock_free=201603L 三方相同
- **判定：支持**。
