# clang-23.1.7 `ninja check-all`（开发者最严格 in-tree 目标）实跑结果 — 2026-12-29

- 命令：`systemd-run --user --unit=gopi-clang23-checkall-strict … ninja -j2 check-all`（在 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7`，Release + LLVM_ENABLE_ASSERTIONS=ON，CMAKE_BUILD_TYPE=Release）
- 起止：2026-12-29T03:42:07+08:00 → 2026-12-29T04:05:50+08:00（**23m23s**；Testing Time 1403.85s）
- 日志：`/mnt/sda1/gccdev/clang23-checkall-strict.log`（1687B）
- 退出：`NINJA_RC=0`；`grep -c '^FAIL:'` = **0**（无 Failed 行）

## 汇总行（原样）
```
Total Discovered Tests: 130104
  Skipped          :   417 (0.32%)
  Unsupported      : 41928 (32.23%)
  Passed           : 87667 (67.38%)
  Expectedly Failed:    92 (0.07%)
NINJA_RC=0 2026-12-29T04:05:50+08:00
```
- 算术守恒：87667 + 417 + 41928 + 92 = 130104 ✓（无 Failed）
- 其中第 2/3 步 python bindings：`Ran 181 tests in 1.930s OK`；`-- Testing: 90220 tests, 8 workers --`（lit 主批次）
- 与 12-22/23 另一次同树 check-all 记录（87667 Passed / 92 XFAIL / 417 Skipped / 41928 Unsupported / 0 Failed / 3h52m）逐项吻合 → 今天这次 **数值完全相同**，说明该构建树自 12-23 以来状态稳定、无回归。

## 结论
1. 「开发者最严格 in-tree 目标」= `ninja check-all`（官方 TestingGuide.md:105-140，DeveloperPolicy.md:907「check-all must pass」）在本机 23.1.7（Release+assertions ON）**全部通过、0 FAIL**，用时 23m23s（8 worker，-j2）。
2. 这验证本地 clang-23.1.7 编译/安装正确、无测试回归；与「报错位置错位」的结论一致：错位是 UAF 缺陷，不影响 test suite（该 UAF 触发面不在现有 lit 覆盖里 —— 现有回归套件里没有覆盖显式特化实参含 lambda 的诊断位置）。
3. 外部 llvm-test-suite（whole program）与 bootstrap stage2-check-all 未跑（官方属集成/性能、bootstrap 专属），本报告不把它们计入。

## 口径缺口（PM 04:07 指出，已补测 04:11–04:16）—— check-all 的两个子面分开报

**事实**：本 build 的 `CMakeCache.txt` 是 `LLVM_BUILD_TESTS=OFF`（`LLVM_INCLUDE_TESTS=ON`、`CLANG_INCLUDE_TESTS=ON`）。`ninja check-all` 的 3 步 = ① Preparing lit tests ② `llvm-lit -sv utils/mlgo-utils tools/clang/test utils/lit test` ③ python bindings unittest；**不含 gtest 单元测试**（`LLVM_BUILD_TESTS` 官方原文 CMake.md:407-413：「Include LLVM unit tests in the 'all' build target. Defaults to OFF. Targets for building each unit test are generated in any case」→ 目标存在但 check-all 不跑它们）。所以「check-all 全过」须写明是 **lit + python bindings**，unit 面单独跑。

### 面 1：lit 回归（check-all 的 lit 批次）
- 命令：`ninja -j2 check-all`（unit gopi-clang23-checkall-strict）
- 起止 2026-12-29T03:42:07 → 04:05:50（Testing Time 1403.85s，8 workers，NINJA_RC=0）
- 原样汇总行：
```
-- Testing: 90220 tests, 8 workers --
Total Discovered Tests: 130104
  Skipped          :   417 (0.32%)
  Unsupported      : 41928 (32.23%)
  Passed           : 87667 (67.38%)
  Expectedly Failed:    92 (0.07%)
```
- 守恒：87667+417+41928+92 = 130104，**Failed 行不存在**，`grep -c '^FAIL:'` = 0。
- 套件拆分（`llvm-lit --show-suites utils/mlgo-utils tools/clang/test utils/lit test` 实测）：Clang 24946 / LLVM 64448 / lit 92 / mlgo-utils 7 / Clang-Unit 105 / LLVM-Unit 622 = 90220。

### 面 2：python bindings
- `Ran 181 tests in 1.930s` / `OK`（check-all 第 3 步，日志在行内）

### 面 3：gtest 单元测试（check-all 不含，须单独跑）
- 命令：`cd /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/tools/clang/unittests && ./AllClangUnitTests --gtest_brief=1`
- 本机独立两次跑结果一致（我 04:11-04:16 unit gopi-clang23-gtest，日志 `/mnt/sda1/gccdev/clang23-gtest.log`；PM 04:0x 自己另跑一次）：
```
[==========] 27150 tests from 553 test suites ran. (305908 ms total)
[  PASSED  ] 27146 tests.
[  SKIPPED ] 4 tests.
GTEST_RC=0
```
- **FAILED 0**（日志中 `error: unknown argument '-emit-header-unit'`、`input.cc` 等是 gtest 负向用例自打印，不是失败；无 `[  FAILED  ]` 行）。
- 另：log 开头显示该二进制是 assertions 构建（`Build config: +assertions`，clang version 23.1.7 …0b4c75388d8b），`ldd` 系统 libstdc++.so.6。

### 面 4（附加）：lit unit 套件单跑（为口径核对）
- `./bin/llvm-lit -v tools/clang/test/Unit`：Total Discovered 29051 / Passed 29045 / Skipped 6（74.68s）
- `./bin/llvm-lit -v test/Unit`（LLVM-Unit）：Total Discovered 11560 / Passed 11149 / Skipped 411（20.46s）
- 与面 1 的 Clang-Unit 105 / LLVM-Unit 622 计数不同系 lit 对 GoogleTest 的两种枚举方式，不是矛盾。

## 结论（修正版）
23.1.7（Release+assertions ON）在 in-tree 最严格目标下**三面全绿**：lit 87667 Passed / 0 Failed、python bindings 181 OK、gtest 27146 PASSED / 4 SKIPPED / 0 FAILED。`LLVM_BUILD_TESTS=OFF` 导致 check-all 不含 gtest，故上面两个数缺一不可。
