# cpp26-lib-batch-04 — FTLC C++26 库特性实测（20 条）

批次清单：`../cpp26-lib-batch-04.features.txt`（cpp26-lib-raw.tsv 第 63-82 行，P2075R6 … P3068R6）。
环境：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7；`-std=c++26 -O0`；ftlc 带 `FTLC_NOCACHE=1`；
clang = clang23 + libstdc++11 headers（`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`）；
`clangctl` = 仅作对照，clang23 + gcc16 libstdc++ headers（不是三方矩阵的一部分，用来区分「clang 旧 header」与「ftlc 缺实现」）。
沙盒：`mktemp -d /tmp/ftlc-lib04-*`；全部中间文件在沙盒。

## 布局
- `<feature-id>/case.cpp` 正面用例（穿透性：典型用法 + 边界/反例）
- `<feature-id>/cmd.txt` 复现命令
- `<feature-id>/result.txt` 三方 + clangctl 的 compile rc / run rc / stdout md5 / 错误首行
- `<feature-id>/verdict.md` 判定 + 规范引用 + 为什么引入
- `<feature-id>/min/` 最小复现（DIFF 必有；其他也有）
- `<feature-id>/issue-draft.md` + `dedup-search.txt` — 仅 DIFF 候选（9 条）

## batch-result.tsv 列（无表头，恰 20 行）
`feature_id	feature	paper	gcc_cc	clang_cc	ftlc_cc	run_same	verdict	note`

## 结论（20 条）
- **7 支持**：P3168R2 optional range、P2389R2 mdspan dims、P2968R2 std::ignore、P2997R1 indirectly_invocable、P3247R2 is_trivial deprecation、P3136R1 algorithm function objects、P3508R0/P3369R0 constexpr memory algorithms
- **10 DIFF**（gcc=clang 接受、ftlc 拒/异）：P2075R6 philox_engine、P2985R0 is_virtual_base_of、P3138R5 cache_latest_view、P3379R0 expected 比较约束、P2897R7 aligned_accessor、P2897R7 is_sufficiently_aligned、P2835R7 atomic_ref::address、P3323R1 cv atomic、P3309R3 constexpr atomic（#888/#1223 家族，无新 issue）、P3370R1 C23 头文件
- **3 ftlc-unsupported**：P1928R15 <simd>（known #937）、P3325R5 execution environments（三方都未实现）、P3068R6 constexpr exception types（仅 gcc 实现，clang 也拒）
- FTM 宏差异归 known #701（__cpp_lib_philox_engine / optional_range_support / is_virtual_base_of / mdspan / ranges_cache_latest / aligned_accessor / is_sufficiently_aligned / raw_memory_algorithms / stdckdint_h / stdbit_h 等 ftlc 未定义）。
