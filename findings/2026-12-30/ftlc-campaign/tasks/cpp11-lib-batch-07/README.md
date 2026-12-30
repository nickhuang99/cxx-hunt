# cpp11-lib-batch-07 — FTLC C++11 numeric（分布 / valarray / math / 宏）实测（20 条）

清单：`../cpp11-lib-batch-07.features.txt`（20 条，cppreference since-cxx11 成员表，numeric 部分）。

## 布局
- `<feature>/case.cpp` —— 穿透性正例（三方 `-std=c++11 -O0`）
- `<feature>/cmd.txt`、`result.txt` —— 真实命令与三方矩阵（compile rc / run rc / stdout / md5 / stderr 首行；多 .cpp 时按 `## <file>` 分节）
- `<feature>/verdict.md` —— 四态判定 + 为什么引入 + 标准依据
- `make_cases.py` / `run_batch.py` / `gen_verdicts.py` —— 用例生成、三方跑批、verdict+tsv 生成脚本
- DIFF 项（9）：各目录有 `probe_param_type.cpp`（真实形状）、`min_repro.cpp`（最小复现）、`dedup-search.txt`、`issue-draft.md`（同一前端根因，查重无同形状 → new issue-draft）

## 判定汇总（20 条）
- (id 1–20 见 `batch-result.tsv`) 支持 11：valarray-begin、valarray-end、uniform-int-distribution-operator-ltltgtgt、
  math-ceil、math-round、math-floor、math-abs、poisson-distribution-operator-cmp、
  uniform-int-distribution-operator-call、huge-val、infinity
- DIFF 9（同一前端根因，new issue-draft，未找到重复）：
  normal / lognormal / chi-squared / cauchy / fisher-f / student-t / discrete /
  piecewise-constant / piecewise-linear distribution
  - case.cpp 三方一致（cc=0 run=0 同 stdout md5）
  - DIFF 触发：以 qualified template-id 的函数式转型做直接初始化，如
    `std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5, 2.5));`
    gcc/clang cc=0，ftlc cc=1 `error: expected ')' but found '('`
  - 最小复现：`S<int>::T2 x(S<int>::T2(3));`（template typedef）——同样 ftlc cc=1
- 拒绝 0、ftlc-unsupported 0

## 环境
ftlc 0.5.5 (x64-linux) sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (HEAD 04df8fc49ed8)
gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，`FTLC_NOCACHE=1`。
clang 口径（brief 口径的 `-isystem /usr/include/c++/11` 与 gcc16 头存在同一文件双版本风险且缺 `-lm`，
本批统一改用 gcc16 头 + `-lm`）：
`-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm`。
