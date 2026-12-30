# p2752r3-static-storage-braced-init — P2752R3 DR11: Static storage for braced initializers

**判定：支持**

- **规范依据**：P2752R3（DR11，C++11 起追溯）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.init.list.html` [dcl.init.list]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/list_initialization.html`（CWG 表 P2752R3 行：backing arrays with overlapping lifetime may overlap）
- **为什么引入**：让 std::initializer_list 的底层数组可以放在静态存储（static/thread_local/constexpr 场景），避免 C++11..23 的悬垂 backing array。
- `case.cpp`：`constexpr std::initializer_list<int> kglobal = {1,2,3};` + `static std::initializer_list<int> il = {10,20,30};`（`gptr()` 两次返回同一 `il.begin()` 指针），三方 cc=0、run_rc=0、stdout `10 30 6 2 same=1 3`（md5 `ea0a08139bebd7e2525c882359b570ea`）一致。
- 额外探针 `neg_constexpr_begin.cpp`：`static_assert(il.begin()[1] == 2);` 三方 cc=0；ftlc 只出 `warning: static assertion not checked ... [-Wstatic-assert-unchecked]`（#888/#925 同族的已知静态断言不检查行为，非本特性 DIFF），gcc/clang 实际检查通过。
- **结论**：三方一致通过 → **支持**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
