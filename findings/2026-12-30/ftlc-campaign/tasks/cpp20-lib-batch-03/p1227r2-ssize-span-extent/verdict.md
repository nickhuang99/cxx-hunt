# p1227r2-ssize-span-extent — std::ssize() and unsigned extent for std::span (P1227R2)

**判定：支持**

- **规范**：cppreference `iterator/size.html`（std::ssize）、`container/span.html`（extent 为 size_t）；ISO `[iterator.range]`/`[span.cons]`；P1227R2。
- **为什么引入**：容器 size 是无符号导致 `size()-1` 下溢；提供 `std::ssize` 返回 `ptrdiff_t`，并把 span 的 Extent 类型统一为无符号 `size_t`（避免 `-1` 被当动态 extent 之外）。
- **正例**：case.cpp：`std::ssize(vector)` 与 `ssize(span)` 均为 `ptrdiff_t`；`static_assert(is_unsigned_v<decltype(std::span<int>::extent)>)`、`span<int,3>::extent == 3`、`ssize(span)` 返回 ptrdiff_t；三方 cc=0 run_rc=0，stdout md5 bb465bb15282770dabb994923756c2d1 一致（`n1=4 n2=3 size=3 ext=18446744073709551615 nonneg=1`）。
- **边界/负例**：`ssize(s) >= 0` 有符号比较正确（非负）。
- **FTM**：`__cpp_lib_ssize` 三方同为 201902L。
- **结论**：支持。
