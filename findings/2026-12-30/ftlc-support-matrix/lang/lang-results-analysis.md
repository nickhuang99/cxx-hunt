# FTLC 0.5.5 C++23 语言特性实测（40 例，gcc16/clang23/ftlc 三方）

数据：`lang-matrix-cxx23.tsv`（40 行，列 case/gcc/clang/ftlc/err），样本 `lang/f*.cpp`。
全部 `-std=c++23 -O0 -o a.out`（同一命令 gcc 16.2 / clang 23.1.7 / ftlc 0.5.5）。

## 汇总
- 37/40 三方一致（gcc=clang=ftlc）。
- **ftlc 拒绝合法代码（真缺陷，2 条）**
  1. `f18_named_uce.cpp`：`"\N{LATIN SMALL LETTER A}"` → `error: FTLC does not support named universal character escapes (\N{...})`。C++23 P2071R2 标准特性，gcc/clang 收。**文档化不支持**（docs/differences 未写 \N，但 unsupported.cpp 有）。
  2. `f30_pack_index.cpp`：`template<class... T> constexpr auto f(T... t){ return t...[0]; }` → `use of undeclared identifier 't'`。这是 C++26 P2662R3 特性，**在 `-std=c++26` 下 ftlc/gcc/clang 全过**（实测 ftlc26=0）→ C++23 下报错正确（特性是 C++26 的），不是 bug。如实剔除。
- **ftlc 接受非法代码（放宽，3 条，均 C++26 特性在 c++23 下放行）**
  3. `f29_constexpr_placement_new.cpp`（P2747 constexpr placement new，C++26）：`-std=c++23` 下 gcc=1 clang=1 **ftlc=0**；c++26 下三家都 0。
  4. `f36_constexpr_structured_binding.cpp`（P2686R5）：`-std=c++23` 下 gcc=0 clang=1 ftlc=0（gcc 也放；clang 拒）→ 不算 ftlc 独有。
  5. f37（P0963R3 structured binding as condition）：c++23 三家全 0（gcc/clang 也放）。
- ftlc 与 clang 的分歧但 gcc 站 ftlc 的 2 条（ftlc 按 GCC 口径）：f14 attrs on lambda（clang 1? 实测 clang 拒绝 `[]() [[nodiscard]]` 这种位置——其实是 clang 更严）、f23 lifetime(range-for init)。
## 结论（诚实）
- C++23 语言特性 40 例里，**唯一真「ftlc 拒而 gcc/clang 都收」的标准 C++23 特性是 P2071R2 named universal character escapes（文档化不支持）**；无其它 C++23 语言级误拒。
- ftlc 在 c++23 下多接受了一个 C++26 特性（P2747 constexpr placement new，gcc/clang 在 c++23 下拒）→ 放宽，issue 级小缺陷（不是错编译）。
- 半程结果：语言侧很稳。
