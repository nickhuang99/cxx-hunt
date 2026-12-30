# p1020r1-make-unique-for-overwrite — Smart pointer creation with default initialization (P1020R1 + P1973R1)

**判定：支持**

- **规范**：cppreference `memory/make_unique_for_overwrite`、`memory/make_shared_for_overwrite`、`memory/allocate_shared_for_overwrite`；ISO `[util.smartptr.shared.create]`/`[unique.ptr.create]`；P1020R1、P1973R1（shared_ptr 的 for_overwrite）。
- **为什么引入**：需要「默认初始化（不填零）」的批量分配时省去 memset/值初始化开销（make_unique/make_shared 会值初始化）。
- **正例**：case.cpp：`make_unique_for_overwrite<Counting>()`、数组版 `Counting[]`×3（用户提供的默认构造被执行，计数=6）、`make_shared_for_overwrite<Counting>()`、`allocate_shared_for_overwrite<Counting>(al)`、`make_unique_for_overwrite<int>()` 写后读 99、零长度数组；三方 cc=0 run_rc=0，stdout md5 52373e24eaa7c055949a9200c177729d 一致（`v=42,42,42,42,42 ctor_n=6 pi=99 pz_null=0`）。
- **边界/负例**：零长度数组返回非空 unique_ptr（三方一致 pz_null=0）；`int` 值为默认初始化（不读未初始化值，只在写入后读）。
- **FTM**：`__cpp_lib_smart_ptr_for_overwrite` ftlc 未定义，gcc/clang=202002L → 已知 #701 族（宏缺失但功能工作；#701 明列此宏），不另报。
- **结论**：支持。
