# p0591r4-uses-allocator-construction — 支持

**feature**：Utility functions to implement uses-allocator construction · **paper**：P0591R4
- **规范/为什么引入**：cppreference `memory/uses_allocator_construction_args.html` + P0591R4: `uses_allocator_construction_args`, `make_obj_using_allocator`, `uninitialized_construct_using_allocator` implement the uses-allocator protocol generically.
- **用例**：`case.cpp`: class with `allocator_type` + `(allocator_arg_t, alloc, int)` ctor; checks `uses_allocator_construction_args` arity/value, `make_obj_using_allocator`, `uninitialized_construct_using_allocator` into a buffer, and `make_obj_using_allocator<pair<int,string>>`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 797c7b883ffba9e54078c6a7a2172903.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
