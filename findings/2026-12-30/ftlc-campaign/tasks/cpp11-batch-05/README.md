# cpp11-batch-05 — FTLC C++11 语言+库特性实测（9 条）

清单：`../cpp11-batch-05.features.txt`（9 条，来自 cppreference `compiler_support/11.html`；raw `matrix/cpp11-lang-raw.tsv` + `cpp11-lib-raw.tsv`）。

## 布局
- `<feature>/case.cpp` —— 穿透性正例（三方 `-std=c++11 -O0`）
- `<feature>/cmd.txt`、`result.txt` —— 复现命令与三方矩阵（compile rc / run rc / stdout / md5 / stderr 首行）
- `<feature>/verdict.md` —— 四态判定 + 为什么引入 + 标准依据
- `n2928-override-final/neg_*.cpp` —— 负例（三方均拒）
- `n2670-gc-support/{min_repro.cpp,probe_pointer_safety.cpp,issue-draft.md,dedup.txt}` —— DIFF 项
- `n2071-n2072-io-manipulators/{min_repro_money.cpp,probe_time_hexfloat_only.cpp,dedup.txt}` —— ftlc-unsupported 拆项
- `n1429-regex/probe_posix_grammar.cpp` —— POSIX 语法子项探针（known #727）
- `run_batch.py` —— 三方跑批脚本（沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，FTLC_NOCACHE=1）

## batch-result.tsv（9 行 9 列，无表头）
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`
- 支持 7：N3053、N2928、N2343、N1429、N1836、N1913、N2668；DIFF 1：N2670；ftlc-unsupported 1：N2071/N2072。

## 环境
ftlc 0.5.5 (x64-linux) sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (HEAD 04df8fc49ed8)
gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic
