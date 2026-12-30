# p0318r1-unwrap_ref_decay — 支持

**feature**：std::unwrap_ref_decay and std::unwrap_reference · **paper**：P0318R1
- **规范/为什么引入**：cppreference `utility/functional/unwrap_reference.html` + P0318R1: `unwrap_reference_t<T>` (unwraps `reference_wrapper<U>` to U&, else T unchanged) and `unwrap_ref_decay_t<T>` (decays first), used by make_pair/make_tuple.
- **用例**：`case.cpp`: the cppreference example verbatim (11 static_asserts on unwrap_reference_t/unwrap_ref_decay_t incl. reference_wrapper<int&&> -> int&, the `reset` generic lambda with unwrap_reference_t<T>) and prints `__cpp_lib_unwrap_ref`.
- **实测**：three-way cc=0, run_rc=0; runtime output `r: 1|r: 2|` identical, only the FTM line differs: gcc/clang `201811`, ftlc `no_macro` (md5 dc8291138595ece194648f93cd1133cb vs 746c2fb8fe1e7f1d185ce9176e59e27f) — `__cpp_lib_unwrap_ref` is undefined in ftlc, known issue #701 (43 undefined macros), NOT re-filed; functionality identical.
- **判定**：支持。
- **备注（已知 #701）**：FTM __cpp_lib_unwrap_ref undefined = known #701.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
