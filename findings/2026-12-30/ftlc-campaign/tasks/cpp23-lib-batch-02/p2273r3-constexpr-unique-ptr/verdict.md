# p2273r3-constexpr-unique-ptr — constexpr std::unique_ptr (P2273R3)

**判定：支持**

- **规范**：cppreference `memory/unique_ptr.html`；P2273R3。
- **为什么引入**：让 unique_ptr 可用于 constexpr 表达式（常量求值里管理缓冲），C++23 起 unique_ptr 的成员为 constexpr。
- **正例**：case.cpp：constexpr 里的 make_unique<int>/make_unique<int[]>/move/reset/==nullptr，static_assert(test_ptr()==142)、static_assert(test_arr()==7)；三方 cc=0 run_rc=0 md5 5336487bf444a2ebe5d71af75e709afe 一致（'cp=142 arr=7 q=7 p_null=1'）。
- **边界/负例**：未写非法负例（constexpr 内的悬垂/遗漏 reset 属另一类；static_assert 已覆盖正负值）。
- **FTM**：`__cpp_lib_constexpr_memory`：ftlc **未定义**，gcc=202202L，clang=202202L → 属已知 #701（宏未定义），功能实测可用，不另报。
- **结论**：支持 — 功能支持；__cpp_lib_constexpr_memory 缺(ftlc) vs 202202L(gcc/clang) 属 #701。
