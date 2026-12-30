# p0722r3-destroying_delete — 支持

**feature**：std::destroying_delete_t · **paper**：P0722R3
- **规范/为什么引入**：cppreference `memory/new/destroying_delete_t.html` + P0722R3: `operator delete(T*, std::destroying_delete_t)` makes the delete-expression hand the whole deletion to the class (the operator must run the destructor itself). Introduced for variable-sized/variable-alignment allocations inside a class.
- **用例**：`case.cpp`: class with `operator delete(Resource*, std::destroying_delete_t)` that calls `std::destroy_at` then `::operator delete`; static counters prove destructor runs exactly once; `is_empty_v<destroying_delete_t>`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 7e081c10e27b11d23e2642e016b3a1c5 (`id=7 destroyed=1 deleted=1|`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
