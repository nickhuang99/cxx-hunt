# cpp11-batch-06 — FTLC C++11 numeric（Floating-point environment + 19 个 <random>）实测（20 条）

清单：`../cpp11-batch-06.features.txt`（20 条，cppreference C++11 since 成员表）。

## 布局
- `<feature>/case.cpp` —— 穿透性正例（三方 `-std=c++11 -O0`）
- `<feature>/cmd.txt`、`result.txt` —— 真实命令与三方矩阵（compile rc / run rc / stdout / md5 / stderr 首行）
- `<feature>/verdict.md` —— 四态判定 + 为什么引入 + 标准依据
- `make_cases.py` / `run_batch.py` / `gen_verdicts.py` —— 用例生成、三方跑批、verdict+tsv 生成脚本
- DIFF 项（7）：各目录有最小复现/探针 `.cpp` + `dedup-search.txt` + `issue-draft.md`（全部为 known issue，不新开）

## 判定汇总（20 条）
- 支持 13：floating-point-environment、generate-canonical、uniform-int-distribution、uniform-real-distribution、
  bernoulli / binomial / negative-binomial / geometric / poisson / exponential / gamma / weibull / extreme-value distribution
- DIFF 7（全部命中 open known issue，不新开）：
  - discard-block-engine → known #1002 item 4 (r>p accepted)
  - independent-bits-engine → known #1002 item 5 (w>digits accepted)
  - shuffle-order-engine → known #1002 item 3 (k=0 accepted)
  - linear-congruential-engine → known #1002 item 1 (seed_seq k for m=2^32) + item 2 (a>=m accepted)
  - mersenne-twister-engine → known #1080 item 1 (narrow w out of range)
  - random-device → known #1080 item 3 (copyable)
  - subtract-with-carry-engine → known #1141 (s>r accepted)
- 拒绝 0、ftlc-unsupported 0

## 环境
ftlc 0.5.5 (x64-linux) sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (HEAD 04df8fc49ed8)
gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，`FTLC_NOCACHE=1`。
clang 补口径（brief 口径在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头且缺 -lm）：
`-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`。
