# cpp17-lang-batch-02 — FTLC C++17 语言特性实测（10 条）

批次清单：`../cpp17-lang-batch-02.tsv`（10 条，源自本地 cppreference `compiler_support/17.html`）。

## 布局
- `<feature-id>/case.cpp` —— 正面用例（`-std=c++17 -O0` 三方）
- `<feature-id>/cmd.txt` —— 复现命令（含沙盒约定）
- `<feature-id>/result.txt` —— 三方 compile rc / run rc / 输出 md5 / 输出原文
- `<feature-id>/verdict.md` —— 判定（支持/拒绝/ftlc-unsupported/DIFF）+ 依据 + 文档引用 + 为什么引入
- `<feature-id>/issue-draft.md` —— 仅 DIFF 者（P0061R1）
- 额外探针：各 feature 目录下 `ext_*.cpp` / `repro_*.cpp` / `ftm_probe.cpp` / `e*.cpp` / `i*.cpp`
  （反例、边界、feature-test 宏探针）；执行证据（err 文件等）在
  `/home/nick/.gopi/sessions/01a2c409-f81f-7733-8911-245ed79de140/sandbox` 与 `.../probes`
- `run3x.sh` —— 本批次三方对照脚本（-std=c++17 -O0，ftlc 带 FTLC_NOCACHE=1，clang 带 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++）

## batch-result.tsv 列（无表头，恰 10 行数据）
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`（TAB 分隔）
- `*_cc`：该编译器对 `case.cpp` 的 compile rc（0=成功）。全部 10 条 case.cpp 三方编译 rc=0 且运行输出逐字节相同（run_same=true）。
- DIFF 来自非法写法的接受差异（P0061R1 三条反例），见其 issue-draft.md；FTM 宏值偏低（#701 类）在 note 里注明。

## 环境
ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic
