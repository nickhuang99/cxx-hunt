<!-- doc-class: normative -->
# 12-22 笔记 07：clang-17.0.6 check-all 重跑（带 LD_LIBRARY_PATH）—— 0 FAIL，全量完成

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-17.0.6`（Release+assertions ON，LLVM_BUILD_TESTS=ON）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang17-check-all`，MainPID 2657186）
- 起止：2026-12-22T06:19:54 CST → 06:35:01 CST（15m07s）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 1h50m08s
- 日志：`findings/2026-12-22/evidence/clang17-check-all-journal-rerun.txt`（3742 行，含首跑+重跑两段）
- 重跑段原文：
```
Ran 129 tests in 0.725s   (python bindings)
OK
[2/3] Running all regression tests
-- Testing: 66090 tests, 8 workers --
Testing Time: 894.30s
  Skipped          :   355
  Unsupported      : 27800
  Passed           : 60833
  Expectedly Failed:    85
END 2026-12-22T06:35:01+08:00 rc=0
```
- 无 `Failed` 行（lit 对 0 计数不打印）；求和 355+27800+60833+85 = 89073 条（含 gtest 展开后单元测试项，与 `-- Testing: 66090` 的 lit 计数口径不同，同其他版本）。
- 首跑 249 FAIL（见笔记 06）在此次重跑全部消失，证实全部为 GLIBCXX_3.4.32 运行库环境问题。

## clang check-all 全量汇总（4 个版本，均 rc=0 / FAIL 0 / assertions ON）
| 版本 | Passed | Unsupported | XFAIL | Skipped | 墙钟 |
|---|---|---|---|---|---|
| 22.1.8 | 81860 | 38790 | 95 | 407 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 15m07s |
