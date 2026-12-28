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
