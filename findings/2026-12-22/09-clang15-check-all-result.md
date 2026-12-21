<!-- doc-class: normative -->
# 12-22 笔记 09：clang-15.0.7（Release+assertions ON）check-all 全量结果

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-15.0.7`（LLVM_BUILD_TESTS=ON）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang15-check-all`，MainPID 3156240）
- 起止：06:51:5x → 07:45:36 CST（约 54m）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 2h50m04s
- 日志：`findings/2026-12-22/evidence/clang15-check-all-journal.txt`
```
-- Testing: 58572 tests, 8 workers --
Testing Time: 724.07s
  Skipped          :    91
  Unsupported      : 23315
  Passed           : 56856
  Expectedly Failed:    87
END 2026-12-22T07:45:36+08:00 rc=0
```
- `FAIL:` 计数 0，无 Failed 行；算术 91+23315+56856+87 = 80503（gtest 展开口径）。
- 前置 698/699 步编译了 LLVM unittests。

## clang check-all 全量汇总（6 个版本，均 rc=0 / FAIL 0 / assertions ON）
| 版本 | Passed | Unsupported | XFAIL | Skipped | 墙钟 |
|---|---|---|---|---|---|
| 22.1.8 | 81860 | 38790 | 95 | 407 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 15m07s |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 14m10s |
| 15.0.7 | 56856 | 23315 | 87 | 91 | ~54m |
