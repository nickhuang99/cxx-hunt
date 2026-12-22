<!-- doc-class: normative -->
# 12-22 笔记 10：clang-14.0.6（Release+assertions ON）check-all 全量结果

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-14.0.6`（LLVM_BUILD_TESTS=ON）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang14-check-all`，MainPID 3407165）
- 起止：07:46:32 → 08:03:25 CST（16m53s）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 2h03m20s
- 日志：`findings/2026-12-22/evidence/clang14-check-all-journal.txt`
```
Ran 126 tests in 0.972s   (python bindings)
OK
-- Testing: 76918 tests, 8 workers --
Testing Time: 1000.67s
  Skipped          :    55
  Unsupported      : 22217
  Passed           : 54560
  Expectedly Failed:    86
END 2026-12-22T08:03:25+08:00 rc=0
```
- `FAIL:` 计数 0，无 Failed 行；算术 55+22217+54560+86 = 76918（等于 `-- Testing: 76918`）。

## clang check-all 全量汇总（7 个版本，均 rc=0 / FAIL 0 / assertions ON）
| 版本 | Passed | Unsupported | XFAIL | Skipped | 墙钟 |
|---|---|---|---|---|---|
| 22.1.8 | 81860 | 38790 | 95 | 407 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 15m07s |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 14m10s |
| 15.0.7 | 56856 | 23315 | 87 | 91 | ~54m |
| 14.0.6 | 54560 | 22217 | 86 | 55 | 16m53s |
