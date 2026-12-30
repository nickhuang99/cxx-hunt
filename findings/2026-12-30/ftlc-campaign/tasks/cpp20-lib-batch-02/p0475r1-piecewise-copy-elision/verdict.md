# p0475r1-piecewise-copy-elision — 支持

**feature**：DR11: Guaranteed copy elision for piecewise construction · **paper**：P0475R1
- **规范/为什么引入**：P0475R1 (DR against C++11): `pair(piecewise_construct, ...)` must not require the element types to be copyable — it constructs in place from the two tuples; also propagated through `scoped_allocator_adaptor::construct(pair*, piecewise_construct_t, tuple, tuple)`.
- **用例**：`case.cpp`: `std::pair<Immovable,Immovable>` (deleted copy ctor) built with `piecewise_construct`; same via `scoped_allocator_adaptor::construct`; plus a pair of move-only `unique_ptr` and `string`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 66961a48dc114864383cfeadd281f04b (`1 2|3 4|5 hi|`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
