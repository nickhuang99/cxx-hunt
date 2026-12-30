# cpp20-lib-batch-09 — FTLC C++20 iterator concepts/bits 实测（20 条）

- 清单：`../cpp20-lib-batch-09.features.txt`（20 条 feature，C++20 since），逐一对应 `01`–`20` 目录，无遗漏。
- 标准口径：`-std=c++20 -O0` 三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`, `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`-nostdinc++ -isystem .../include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L.../lib64 -lstdc++ -latomic`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run：`/tmp/ftlc-worker-DQcQyf`）；HOME/TMPDIR 在沙盒内；未写源码树或共享目录。
- 脚本：`run3c20.sh <case.cpp> <sandbox>`（单例）、`gen-results.sh <sandbox>`（全 20 目录生成 result.txt）、`gen-verdicts.py`（生成 cmd.txt / verdict.md / batch-result.tsv）。
- 每目录：`case.cpp`（穿透性正例 + 反例断言）、`cmd.txt`、`result.txt`（三方矩阵 + md5）、`verdict.md`。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 19 支持 + 1 DIFF + 0 拒绝 + 0 ftlc-unsupported）

| verdict | count | dirs |
|---|---|---|
| 支持 | 19 | 01–05, 07–20 |
| DIFF | 1 | 06-sentinel_for（新 issue 候选：ftlc 把 std::vector/std::string 迭代器当成原始指针） |
| 拒绝 / ftlc-unsupported / not_run | 0 | — |

## 唯一 DIFF：06-sentinel_for

正例三方同输出 md5 03e43e2def33e037ae41237517319b3e（ptr_ptr=1 ptr_long=0 ptr_snt=1 ptr_badsnt=0）；
唯一分歧 `sentinel_for<Snt, std::vector<int>::iterator>`：gcc/clang = 0，ftlc = 1。
根因（实测）：`std::is_same_v<std::vector<int>::iterator, int*> == 1`，`std::iterator_traits<>` 与 int* 相同
（gcc/clang 为 `__gnu_cxx::__normal_iterator`）。`repro_min.cpp` 最小复现；`probe_neg_veciter_is_ptr.cpp`
探针输出 gcc/clang `vi_is_intptr=0 si_is_charptr=0 traits_same_as_ptr=0 snt_vi=0 ptr_vi=0 snt_pi=1`
vs ftlc `1 1 1 1 1 1`。查重 9 条 GitHub 查询 + 本地 1274-issue 快照 0 命中 → `issue-draft.md`（HP 复核后再提）。

## FTM 备注（不计票，属 known #701）

含 `<iterator>` 后 `-dM -E` 实测：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；
`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L。FTM 差异属 known #701，只记备注，不影响 verdict。
