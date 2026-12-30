# cpp20-lib-batch-15 — FTLC C++20 iterator 剩余 20 成员/特性实测

- 清单：`../cpp20-lib-batch-15.features.txt`（20 条 feature，C++20 since），逐一对应 `01`–`20` 目录，无遗漏。
- 标准口径：`-std=c++20 -O0` 三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`, `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`clang-23 -nostdinc++ -isystem .../include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L.../lib64 -lstdc++ -latomic`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run：`/tmp/ftlc-worker-L3iAep`）；HOME/TMPDIR 在沙盒内；未写源码树或共享目录。
- 脚本：`gen-cases.py`（生成 20 份 case.cpp）、`gen-results.sh <sandbox>`（全 20 目录 result.txt + `<sandbox>/records.tsv`）、
  `gen-verdicts.py <sandbox>`（cmd.txt / verdict.md / batch-result.tsv）。
- 每目录：`case.cpp`（穿透性正例 + 反例断言）、`cmd.txt`、`result.txt`（三方矩阵 + md5）、`verdict.md`；
  DIFF 另有 `repro_min.cpp` / `probe_ftlc_source_terms.cpp` / `dedup-search.txt` / `issue-draft.md`。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 17 支持 + 3 DIFF + 0 拒绝 + 0 ftlc-unsupported）

| verdict | count | dirs |
|---|---|---|
| 支持 | 17 | 04–20 |
| DIFF | 3 | 01-indirect_binary_predicate、02-indirect_equivalence_relation、03-indirect_strict_weak_order（同一根因，1 条 issue 候选） |
| 拒绝 / ftlc-unsupported / not_run | 0 | — |

## 唯一根因（3 条 DIFF）

`indirect_binary_predicate` / `indirect_equivalence_relation` / `indirect_strict_weak_order` 三个 concept
在 ftlc 里只检查 **1 种组合**（`predicate<F&, iter_reference_t<I1>, iter_reference_t<I2>>`），
而 [iterator.concept.indirectbinarypredicate] 等要求 4 种组合（`indirect-value-t` 与 `iter_reference_t` 的笛卡尔积）。
用例 `Pure`（只接受同为左值引用或同为纯右值）对 `ByVal`（`iter_value_t=int`, `iter_reference_t=int`）：
gcc/clang = 0，ftlc = 1（过于宽松）。源码 `src/rt/prelude/type_traits.hpp:1066`、`ranges.hpp:127-131`。
查重 9 条 GitHub 查询 + 本地 1274-issue 快照 0 命中（#1258 是 unary 的 P2609R3，不同 concept）→ `issue-draft.md`（HP 复核后再提）。

## FTM 备注（不计票，属 known #701）

含 `<iterator>` 后 `-dM -E` 实测：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；
`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L。FTM 差异属 known #701，只记备注，不影响 verdict。
