# p1032r1-misc-constexpr — Misc constexpr bits (P1032R1)

**判定：DIFF**（正例三方一致；负例探针 ftlc 在 C++20 下接受 C++23 的 constexpr unique_ptr，新候选）

- **规范**：cppreference `compiler_support/20.html`（Misc constexpr bits；P1032R1 覆盖 array 的 constexpr begin/end/swap、fill/fill_n、default_delete、pointer_traits、allocator 等 constexpr 化）；ISO 草案相关 `[array.const]`/`[alg.fill]`/`[unique.ptr.single.asgn]` 注释。注：constexpr `std::unique_ptr` 属 C++23 P2273R3，不是 P1032R1。
- **为什么引入**：把一批只缺 constexpr 关键字的库函数补上 constexpr，使常量求值可复用容器算法与智能指针删除器等。
- **正例**：case.cpp：`constexpr fill_n`、`array::swap`、`array::begin/end`、`default_delete` 默认构造 + `static_assert` 结果；三方 cc=0 run_rc=0，stdout md5 98fc450dacdbc3ab108c93f6d7191919 一致（`sum=9 swap=24 abe=10`）。
- **边界/负例（DIFF）**：`neg_constexpr_unique_ptr.cpp`：`constexpr int f(){ auto p = std::make_unique<int>(41); *p += 1; return *p; }` 在 `-std=c++20 -O0` 下 gcc 16.2.0 cc=1（`variable 'p' of non-literal type std::unique_ptr<int,...> in constexpr function only available with '-std=c++23'`）、clang 23.1.7 cc=1（同义），ftlc 0.5.5 cc=0 且运行输出 42 —— C++23 P2273R3 能力漏进 C++20 模式（另有 `constexpr std::unique_ptr<int> p;` / `p(nullptr)` 同样 ftlc 收）。见 `issue-draft.md` / `dedup-search.txt`。
- **FTM**：`__cpp_lib_array_constexpr` ftlc 未定义 vs gcc/clang=201811L、`__cpp_lib_constexpr_dynamic_alloc` ftlc 未定义 vs gcc/clang=201907L → 已知 #701 族，不另报。
- **结论**：DIFF（new candidate；正例支持 + 负例 C++23 leak）。
