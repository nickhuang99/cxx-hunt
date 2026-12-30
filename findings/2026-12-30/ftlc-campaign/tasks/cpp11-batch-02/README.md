# cpp11-batch-02 — FTLC C++11 语言+库特性实测（11 条）

批次清单：`../cpp11-batch-02.features.txt`（11 条，源自本地 cppreference `compiler_support/11.html`）。

## 布局
- `<feature-id>/case.cpp` —— 正面用例（`-std=c++11 -O0` 三方）
- `<feature-id>/cmd.txt` —— 复现命令（沙盒约定、三方命令、FTM 探针）
- `<feature-id>/result.txt` —— 三方 compile rc / run rc / 输出 md5 / 输出原文
- `<feature-id>/verdict.md` —— 判定 + 依据 + cppreference 本地路径 + 为什么引入 + FTM + 查重
- `ext_*.cpp` —— 边界/反例探针；`repro_*.cpp` —— DIFF 的最小复现
- `issue-draft.md` + `dedup-search.txt` —— 仅 DIFF 者
- `run3x.sh` —— 本批次三方对照脚本（`-std=c++11 -O0`；ftlc 带 `FTLC_NOCACHE=1`；clang 带 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`）

## batch-result.tsv 列（无表头，恰 11 行数据）
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`（TAB 分隔）
- `*_cc` = 该编译器对 `case.cpp` 的 compile rc；11/11 三方 cc=0 且运行输出逐字节相同（run_same=true）。
- DIFF 均来自**非法写法**被 ftlc 接受（或 known #16 的 u8→char8_t）：正例全部三方一致。

## 结论（4 支持 / 7 DIFF）
- 支持（4）：n2258-template-aliases、n2341-alignas、n2437-explicit-conversion-operators、n2439-ref-qualifiers
- DIFF（6 条为新候选，issue-draft.md）：n2341-alignof、n2346-defaulted-deleted-functions、n2347-strongly-typed-enum、n2427-atomic-operations、n2431-nullptr、n2442-unicode-string-literals（DIFF-2 char16_t 字符字面量超码元）
- DIFF 归 known #16（u8 字面量恒为 char8_t，维护者 by design；open #1215 同族）：n2442-unicode-string-literals 的 DIFF-1、n2442-raw-string-literals 的 u8R

## 环境
ftlc 0.5.5 (x64-linux)；源码 HEAD 04df8fc49ed8；gcc 16.2.0；clang 23.1.7；Linux 5.15.0-185-generic
沙盒：mktemp -d /tmp/ftlc-worker-XXXXXX（所有中间产物只在沙盒内）
