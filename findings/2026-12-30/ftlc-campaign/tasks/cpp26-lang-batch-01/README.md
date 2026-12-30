# cpp26-lang-batch-01 — FTLC C++26 语言特性实测（15 条）

批次清单：`../cpp26-lang-batch-01.features.txt`（cpp26-lang-raw.tsv 前 15 条，P2621R3 … P2795R5）。

## 布局
- `<feature-id>/case.cpp` —— 正面用例（`-std=c++26 -O0` 三方）
- `<feature-id>/cmd.txt` —— 复现命令（沙盒约定、三方命令、FTM 探针）
- `<feature-id>/result.txt` —— 每个 .cpp 的三方 compile rc / run rc / stdout md5 / 错误首行
- `<feature-id>/verdict.md` —— 判定（支持/拒绝/ftlc-unsupported/DIFF）+ 规范引用 + 为什么引入
- `<feature-id>/issue-draft.md` + `min.cpp` + `dedup-search.txt` —— 仅 DIFF 者（8 个）
- 额外探针：`neg_*.cpp`（反例）、`probe_*.cpp`（边界/已知 #888 家族）
- `run3x.sh` —— 本批次三方对照脚本（`-std=c++26 -O0`；ftlc 带 `FTLC_NOCACHE=1`）

## batch-result.tsv 列（无表头，恰 15 行数据）
`feature_id	feature	paper	gcc_cc	clang_cc	ftlc_cc	run_same	verdict	note`
- `*_cc` = 该编译器对 `case.cpp` 的 compile rc（全部为 0，三方正例一致）。`run_same` = 三方运行输出逐字节相同。
- 15/15 都有真实 compile + run（无 not_run）。

## 结论
- 6/15 支持：P2558R2、P2752R3、P2662R3、P2864R2、P0609R3、P2795R5（P2752R3 探针 static_assert 只警告属 #888 家族）
- 9/15 DIFF（正例三方一致；反例 gcc=clang 拒、ftlc 收，除 P2308R1 为 ftlc 假拒绝）：
  - P2621R3 不完整 UCN `"\u004"` 被 ftlc 收
  - P1854R4 代理项 `\uD800` 字符串字面量被 ftlc 收（关联 #1246）
  - P2361R6 unevaluated string 带编码前缀 `L"wide"` 被 ftlc 收
  - P2738R1 constexpr `static_cast<const char*>` 异型 void* 被 ftlc 收
  - P2552R3 `[[nodiscard(1)]]` / `[[deprecated(1,2)]]` 参数不校验
  - P2741R3 `static_assert(1==1, ptr)` 指针消息被 ftlc 收（关联 #361）
  - P2169R4 重复 `_` 形参 `void f(int _, double _)` 被 ftlc 收
  - P2308R1 `A<{3}>` list-init 非类型模板实参被 ftlc 拒（gcc=clang 收）
  - P2748R5 `const int& f(){ return 42; }` 仅警告不报错（关联 #1254）
- 非 DIFF 记录：P2361R6 `\x41` 数字转义（clang 拒、gcc 默认只警告）；P2864R2 enum+float/enum+enum（clang 错、gcc 警告）；P2795R5 `[[indeterminate(1)]]`（gcc 错、clang 未知属性忽略）→ gcc≠clang，不算 DIFF。
- FTM 异常（ftlc）：`__cpp_pack_indexing` / `__cpp_placeholder_variables` / `__cpp_constexpr_cast_from_void` 未定义；`__cpp_static_assert=201411L`、`__cpp_structured_bindings=201606L` → 属既有 #701，不重复报。

## 环境
ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；沙盒 `/tmp/ftlc-c26b01-*`（未写入源码树或共享目录）。
