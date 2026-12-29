# cpp23-lang-batch-02 — FTLC C++23 语言特性实测（11 条）

批次清单：`../cpp23-lang-batch-02.tsv`（11 条，源自本地 cppreference `compiler_support/23.html` raw 行 12-22）。

## 布局
- `<feature-id>/case.cpp` —— 正面用例（`-std=c++23 -O0` 三方）
- `<feature-id>/cmd.txt` —— 复现命令（含沙盒约定、三方命令、FTM 探针）
- `<feature-id>/result.txt` —— 三方 compile rc / run rc / 输出 md5 / 错误首行（每个 .cpp 一节）
- `<feature-id>/verdict.md` —— 判定（支持/拒绝/ftlc-unsupported/DIFF）+ 依据 + cppreference 本地路径 + 为什么引入
- `<feature-id>/issue-draft.md` —— 仅 DIFF 者（P2242R3、P2290R3）
- 额外探针：`neg_*.cpp`（反例）、`probe_*.cpp`（边界/其它位置探针）、`pos_runtime_nonlit.cpp`
- `run3x.sh` —— 本批次三方对照脚本（-std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang 带 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`）

## batch-result.tsv 列（无表头，恰 11 行数据）
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`（TAB 分隔）
- `*_cc` = 该编译器对 `case.cpp` 的 compile rc。`run_same` = 编译成功的编译器运行输出逐字节相同（空 stdout md5=d41d8cd98f00b204e9800998ecf8427e）。
- 11/11 case.cpp 都有真实 compile+run 结果（无 not_run）；P2071R2 ftlc 编译失败 → run=not_run 已在 result.txt 中说明（compile failed）。

## 结论
- 8/11 支持（三方一致）：P2316R2 P2314R4 P2360R0 P2128R6 P2173R1 P2437R1 P2362R3 P2324R2
- 1/11 ftlc-unsupported（文档化不支持，ftlc 明确报错）：P2071R2 \N{...}（lexer_raw.cpp:943 fatal_unsupported）
- 2/11 DIFF（正例三方一致；ftlc 放宽非法写法）：
  - P2242R3：`constexpr int x = non-literal-variable-function call` ftlc 收（gcc/clang 拒）；static_assert 不可求值只警告（#888/#925 同族）
  - P2290R3：空定界转义 `\x{}`/`\o{}`/`\u{}` ftlc 收（gcc/clang 拒）→ 新 issue 候选
- FTM 异常（ftlc）：`__cpp_constexpr=201304L`（gcc/clang=202211L）、`__cpp_multidimensional_subscript=202110L`（应 202211L）、`__cpp_named_character_escapes` 缺失 → 属既有 issue #701。

## 环境
ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic
