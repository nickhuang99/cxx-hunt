# clang 13.0.1 断言树 check-clang + Clang-Unit —— 原始数据交接

> 本文件只交接 [2/3] 全量跑出的**权威原始数字**，供 [3/3] 写 findings 时取用；它不是 findings 本体，也不替代 [3/3] 的归类/条文判定。所有数字均由本人独立从 raw log 复核（非照抄脚本汇总）。

- 任务链：01a25af8（reframe）→ 99c0 [1/3] build → 99de [2/3] lit → 2601c 收口读回 → 99fa [3/3] findings
- 被测对象：`/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/clang`
- 自证（现场命令）：`llvm-config --assertion-mode --build-mode --version` → `ON` / `Release` / `13.0.1`

## 汇总行原文（raw log 逐字，独立 grep 复核）
```
-- Testing: 28349 tests, 8 workers --
Testing Time: 768.67s
  Skipped          :     3
  Unsupported      :  1131
  Passed           : 27189
  Expectedly Failed:    26
```
- 无 `Failed` 行；`grep -cE '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' raw` = **0**

## 三重核对（chain2-summary.txt，2026-12-10T22:37:15）
| 口径 | 数值 | 一致 |
|---|---|---|
| `-- Testing:` 头 | 28349 | — |
| `--show-tests` 枚举 | 28349 | ✓ |
| xunit `SUM_tests` | 28349 | ✓ |
| xunit `SUM_failures` / `SUM_errors` | 0 / 0 | ✓ |
| xunit `testcase_nodes` 合计 | 28349 | ✓ |

- Passed 27189 + Skipped 3 + Unsupported 1131 + ExpectedlyFailed 26 = **28349** ✓
- `LIT_RC=0` / `LIT_WALL_S=771` / `ASSERTION_MODE=ON`

## Clang-Unit
- xunit suite `Clang-Unit`: tests=**14175**, failures=0, skipped=3, testcase_nodes=14175, `contained no tests`=0
- gtest 单跑：`HasNameDeathTest.DiesOnEmptyName` → `[  PASSED  ] 1 test.`，`SINGLE_RUN_RC=0`
- 叶子用例条数（gtest-single.log）= 6114（该口径是 `Name` 叶子行，非 suite 总数，不可与 14175 混用）
- `.lit_test_times.txt`：Unit 目录 MISSING；`clang/unittests` 有 14175 行 —— clang 13 无 `init_shard_size` 分片，与 15/16 的 245/237 shard 数不可比（briefing 第⑧项）

## 证据文件（原始，勿删）
目录：`/home/nick/.gopi/sessions/01a25b37-99de-7dc2-b394-eccc8b66cf09/`
- `raw-clang-13.0.1-asserts.log`（2.7 MB，汇总行与 FAIL 行原始出处）
- `chain2-summary.txt`（三重核对汇总）
- `triple-check.log`（xunit 解析逐项）
- `gtest-single.log`（gtest 单跑原文）
- `lit.state`（末值 `DONE stage=extract`）

## 时序说明（重要，避免误用旧结论）
收口读回任务 01a2601c 在 21:44–22:05 读回时，chain2 仍停在 `WAIT_BUILD`、六件套尚未生成，其 `EV/verdict.txt` 的"未收口/零数字"是**当时真实读数**，已过时。chain2 于 **22:37:15** 真正完成并产出全部六件套（见 `lit.state` 与文件 mtime），本交接文件据此重写权威数字。
