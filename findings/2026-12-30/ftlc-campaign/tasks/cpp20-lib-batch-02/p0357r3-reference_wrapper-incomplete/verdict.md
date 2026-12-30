# p0357r3-reference_wrapper-incomplete — 支持

**feature**：std::reference_wrapper for incomplete types · **paper**：P0357R3
- **规范/为什么引入**：cppreference `utility/functional/reference_wrapper.html` + P0357R3: `reference_wrapper<T>` may be instantiated with an incomplete T (pointer-sized), enabling recursive types.
- **用例**：`case.cpp`: `struct Incomplete;` forward declared then `static_assert(is_class_v<reference_wrapper<Incomplete>>)`, `sizeof == sizeof(Incomplete*)`, pointer slot, then definition and use.
- **实测**：three-way identical: cc=0, run_rc=0, md5 401be239b8c9af28c074c6f5f6cfef10.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
