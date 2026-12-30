# p0898r3-concepts-library — 支持

**feature**：Concepts library · **paper**：P0898R3
- **规范/为什么引入**：cppreference `concepts.html` + P0898R3: C++20 `<concepts>` standard concept definitions (same_as, integral, signed_integral, unsigned_integral, floating_point, derived_from, convertible_to, assignable_from, swappable, equality_comparable, totally_ordered, regular, semiregular, invocable, ...).
- **用例**：`case.cpp`: static_asserts on positive/negative instances for 14 concepts + constrained template `twice<typename T: integral>`; prints results and `__cpp_lib_concepts`.
- **实测**：three-way cc=0, run_rc=0; output identical except `__cpp_lib_concepts`: gcc/clang `202207`, ftlc `202002` (md5 32ebc220680f908405a9cfda860ada15 vs 3b8bd252d402f35ba7387b0244929cae) — FTM value difference, known issue #701 (43 macros undefined / 15 stale), NOT re-filed per brief; functionality identical.
- **判定**：支持。
- **备注（已知 #701）**：FTM __cpp_lib_concepts 202002 vs 202207 = known #701.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
