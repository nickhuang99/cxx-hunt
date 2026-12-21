<!-- doc-class: normative -->
# 12-22 笔记 02：clang-22.1.8（Release+assertions ON）check-llvm / check-llvm-unit / check-clang-unit 全量结果

被测 build：`/mnt/sda2/clangdev/build/clang-22.1.8`（Release, LLVM_ENABLE_ASSERTIONS=ON, LLVM_ENABLE_PROJECTS=clang, LLVM_INCLUDE_TESTS=ON, CLANG_INCLUDE_TESTS=ON；源码 `/mnt/sda2/clangdev/src/llvm-project-llvmorg-22.1.8`）

## 1. check-llvm（`ninja -j2 check-llvm`，unit gopi-clang22-check-llvm）
- 起止：2026-12-22T02:36:31 CST → 03:32:40 CST；`rc=0`，`Result=success ExecMainStatus=0`；CPU 2h31m02s
- 日志原文（journalctl）：
```
-- Testing: 60918 tests, 8 workers --
Testing Time: 457.15s
Total Discovered Tests: 71301
  Skipped          :   401 (0.56%)
  Unsupported      : 33617 (47.15%)
  Passed           : 37213 (52.19%)
  Expectedly Failed:    70 (0.10%)
```
- `FAIL:` 计数 0（grep 全日志=0）；无 Failed 行。算术守恒 401+33617+37213+70 = 71301。
- 该步在跑 lit 前先编译 771/772 步（LLVM unittests 各 gtest 可执行文件 + 示例），全部成功。

## 2. check-llvm-unit（`ninja -j2 check-llvm-unit`，unit gopi-clang22-check-llvm-unit）
- 起止：03:32:54 → 03:33:20 CST，`rc=0`，Result=success，CPU 1m34s
```
Total Discovered Tests: 10974
  Skipped:   401 (3.65%)
  Passed : 10573 (96.35%)
```
FAIL 行 0。算术守恒 10573+401=10974。

## 3. check-clang-unit（`ninja -j2 check-clang-unit`，unit gopi-clang22-check-clang-unit）
- 起止：03:34:55 → 03:35:57 CST，`rc=0`，Result=success，CPU 7m01s
```
Total Discovered Tests: 26509
  Skipped:     6 (0.02%)
  Passed : 26503 (99.98%)
```
FAIL 行 0。算术守恒 26503+6=26509。

## 4. 后续：check-all（`ninja -j2 check-all`，unit gopi-clang22-check-all）已起跑
`check-all` = clang lit suites（tools/clang/test）+ LLVM lit suites（test）+ utils/lit + utils/mlgo-utils + python bindings unittest。job-8 守候退出。
（说明：`check-llvm` 与 `check-all` 有重叠的 LLVM lit 部分，前者独立验证已过；check-all 是官方“全跑”入口。）

原始日志：`findings/2026-12-22/evidence/clang22-check-llvm-journal.txt`（799 行）。
