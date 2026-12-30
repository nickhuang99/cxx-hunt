# p2662r3-pack-indexing — P2662R3 Pack indexing (FTM)*

**判定：支持**

- **规范依据**：P2662R3（C++26）；ISO 草案 [temp.variadic] pack indexing；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/pack_indexing.html`、`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`（__cpp_pack_indexing 202311L）
- **为什么引入**：允许直接 `P...[I]` 取参数包第 I 个元素，不必递归展开；简化 tuple/variant 等库的实现。
- `case.cpp`：`Is...[1]` 函数模板 + `ts...[sizeof...(ts)-1]` 函数参数包，`static_assert` 验证，三方 cc=0、run_rc=0、stdout `8 3`（md5 `39b597df59a468161fe2833d5dd299fc`）一致。
- 反例 `neg_out_of_range.cpp`：`template<int... Is> int f() { return Is...[2]; } f<1,2>()` 越界索引，三方都拒（ftlc `pack index 2 is out of bounds for a pack of size 2`）。
- 探针 `probe_static_assert_oob.cpp`：越界在 `static_assert(f<1,2>()==0)` 里 ftlc 只出 `warning: static assertion not checked`（cc=0），gcc/clang 报错——属 #888/#925 既有静态断言未检查族，已在 verdict 记录，非本特性 DIFF。
- 已知 kernel issue #359（closed，`sizeof(T...[I])` 经 alias 静默为 0）已修；本批中 `sizeof(Ts...[0])` 类用法正常。
- FTM `__cpp_pack_indexing` ftlc 未定义（#701）。
- **结论**：**支持**。
- **FTM**：__cpp_pack_indexing: ftlc 未定义（gcc/clang 有）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
