# cpp26-lib-batch-03 — FTLC C++26 库特性实测（20 条）

批次清单：`../cpp26-lib-batch-03.features.txt`（matrix/cpp26-lib-raw.tsv 的 20 条）。
标准：`-std=c++26 -O0` 三方（ftlc 0.5.5 `FTLC_NOCACHE=1` / gcc 16.2.0 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64` / clang 23.1.7 带 libstdc++-11 头与 `-L.../gcc/x86_64-linux-gnu/11 -lstdc++`）。
补充对照（非官方三方）：`clang-23 -nostdinc++ -isystem .../c++/16.2.0 ...`（文档中记作 clang16h），用来区分「clang 未实现该特性」与「宿主 libstdc++-11 头太旧」。

## 布局
- `<slug>/{case.cpp,cmd.txt,result.txt,verdict.md}` —— 每条 feature 的穿透性用例、命令、三方矩阵、判定。
- DIFF 另带：`min.cpp`（最小复现）、`issue-draft.md`、`dedup-search.txt`（本地 1274 条 issue 快照查重，无 web）。
- 额外反例探针：`p2867/p2869/p2872/neg_removed.cpp`（移除类特性必须 ill-formed）、`p2875/neg_destroy.cpp`、`p2905/neg_rvalue.cpp`、`p2591/neg_sv_sv.cpp`、`p3029/min_mdspan.cpp`。
- 沙盒：`mktemp -d /tmp/ftlc-c26b03-*`，中间文件全在沙盒内，本目录只放交付物。

## 判定汇总（batch-result.tsv，9 列无表头，20 行）
列：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`
- **支持 (14)**：P0493R5 atomic min/max、P0843R14 inplace_vector、P2542R8 views::concat、P2836R1/P2950R0 basic_const_iterator、P2845R8 formatter<path>、P2867R2 remove strstream、P2869R4 remove shared_ptr atomic API、P2872R3 remove wstring_convert、P2875R4 undeprecate polymorphic_allocator::destroy、P2905R2 make_format_args lvalue、P2909R4 format code units、P2944R3 reference_wrapper comparisons、P3107R5/P3235R3 efficient print、P3142R0 println blank lines。
  - 其中 gcc=ftlc=clang16h 全一致 13 条；P2909R4 为 ftlc 独对（ftlc 实现 P2909R4 全部 5 种 code-unit 类型的整数格式；gcc 16.2 libstdc++ 仍未开放 formatter<wchar_t/char16_t/...>，gcc=clang16h=拒；ftlc 符合规范，不列 DIFF）。
  - P2869R4 注：三方（含 gcc 16.2）在 -std=c++26 下都仍接受 std::atomic_load(shared_ptr*)（ftlc threads.hpp:187），移除未被任何一方执行；gcc=ftlc，无 DIFF。
  - P2867R2 注：ftlc 已移除 <strstream>（cc=1 符合标准）；gcc/clang(libstdc++-11) 因 backward/strstream 头仍在而 cc=0（libstdc++ 滞后）。
- **DIFF (4)**：
  - P2591R5 string/string_view 拼接：ftlc 只做 `char`，`std::wstring + std::wstring_view`（及 u16/u32）ftlc cc=1，gcc=clang16h 收 → issue-draft.md
  - P2248R8/P3217R0 算法 list-initialization：`std::ranges::fill(v, {1,2})` / `count(w,{1})` ftlc cc=1（缺默认模板实参 T），gcc=clang16h 收 → issue-draft.md
  - P2642R6 padded mdspan layouts：ftlc 无 `layout_left_padded` / `layout_right_padded`（mdspan_flat.hpp 只有 layout_right/left/stride），gcc=clang16h 收 → issue-draft.md
  - P3029R1 span/mdspan CTAD + integral_constant：ftlc `std::span{begin, integral_constant<size_t,3>{}}` 推导为 dynamic_extent → static_assert 失败；mdspan 半边是既有 OPEN **#810**，span 半边新 → issue-draft.md 注明
- **ftlc-unsupported (2)**：P1068R11 ranges::generate_random（gcc 16.2 / clang / ftlc 三方都未实现）、P2300R10/P3396R0 execution library（三方都未实现；ftlc 的 std::execution 只有并行策略类）。无 gcc/clang 对照 → 不构成 ftlc 缺陷，不提 issue。
- **拒绝 (0)**。
- **FTM（known #701，不重复报）**：ftlc 缺 `__cpp_lib_atomic_min_max` / `__cpp_lib_inplace_vector` / `__cpp_lib_ranges_concat` / `__cpp_lib_reference_wrapper` / `__cpp_lib_format_path` / `__cpp_lib_format_uchar` / `__cpp_lib_mdspan`；`__cpp_lib_print` 202207L vs 202406L、`__cpp_lib_format` 201907L vs 202603L、`__cpp_lib_span` 202002L vs 202311L、`__cpp_lib_string_view` 201606L 等。
- 未跑行：0（20/20 都有真实 compile + run，或三方都 cc=1 时说明原因）。

## 环境
ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8 / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
查重基于本地快照 findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json（1274 条，无 web 访问）。
