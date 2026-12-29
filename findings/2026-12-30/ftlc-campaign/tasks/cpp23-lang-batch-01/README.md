# cpp23-lang-batch-01 — FTLC C++23 语言特性实测（11 条）

批次清单：`../cpp23-lang-batch-01.tsv`（11 条，源自本地 cppreference `compiler_support/23.html`，raw 版 `matrix/cpp23-lang-raw.tsv`）。

## 布局
- `<feature-id>/case.cpp` —— 正面用例（`-std=c++23 -O0` 三方）
- `<feature-id>/cmd.txt` —— 复现命令（含沙盒约定）
- `<feature-id>/result.txt` —— 三方 compile rc / run rc / 输出 md5 / 输出原文 + 额外探针
- `<feature-id>/verdict.md` —— 判定（支持/拒绝/ftlc-unsupported/DIFF）+ 为什么引入 + 规范引用 + 依据
- `<feature-id>/issue-draft.md` —— 仅 DIFF 者（P2223R2、P2201R1）
- 额外探针：`ext_*.cpp` / `repro_*.cpp`（反例/边界）；执行证据在 `/home/nick/.gopi/sessions/01a2c421-b1c0-7a44-98f2-92fefe478193/`
- `run3x.sh` —— 本批次三方对照脚本（-std=c++23 -O0，ftlc 带 FTLC_NOCACHE=1，clang 带 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++）

## batch-result.tsv 列（无表头，恰 11 行数据）
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`（TAB 分隔）
- `*_cc`：该编译器对 `case.cpp` 的 compile rc（0=成功）。11 条 case.cpp 三方编译 rc=0 且运行输出逐字节相同（run_same=true）。
- 判定：9 条 `支持`，2 条 `DIFF`（P2223R2 行拼接不裁 U+000B/U+000C；P2201R1 接受冲突编码前缀拼接），见各自 issue-draft.md。
- 注意：P2186R2 的 `ext_gc_removed.cpp` 在 clang 23.1.7 下 cc=0 是因为本机 clang 用 `/usr/include/c++/11` 旧 libstdc++ 头（GC API 仍在），用 gcc16 头则 clang 也拒；不是 ftlc 行为差异。

## 环境
ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic
