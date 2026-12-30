# p0896r4-ranges — The One Ranges Proposal (P0896R4)

**判定：支持**

- **规范**：cppreference `ranges`（algorithms/views/concepts）；ISO 草案 ranges 各节；P0896R4。
- **为什么引入**：把算法与迭代器按 ranges/concepts 重写，支持 views 管道（filter|transform|take|iota）与 borrowed_range/iterator concepts。
- **正例**：case.cpp：`ranges::sort/count/find/equal`、`views::iota|filter|transform|take` 管道，`static_assert(input_or_output_iterator/indirectly_readable/random_access_iterator/sortable)`；三方 cc=0 run_rc=0，stdout md5 c0df1e044519a94fbbab74885990dfc6 一致（`sorted=1,3,3,5,7,9 cnt3=2 fpos=5 sum=56 n=3 eq=1`）。
- **边界/负例**：管道空/短路与 count 重复元素 3 两次；`ranges::equal(take(a,4), iota(1,5))` 为 true。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L，gcc/clang=202110L → 已知 #701 族（旧值），不另报。
- **结论**：支持。
