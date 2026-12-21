<!-- doc-class: normative -->
# 12-22 笔记 08：clang-16.0.6（Release+assertions ON）`LD_LIBRARY_PATH=… ninja -j2 check-all` 全量结果

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-16.0.6`（LLVM_BUILD_TESTS=ON）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang16-check-all`，MainPID 2910418）
- 起止：06:36:2x → 06:50:42 CST（14m10s）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 1h42m30s
- 日志：`findings/2026-12-22/evidence/clang16-check-all-journal.txt`
```
Ran 127 tests in 0.676s  (python bindings)
OK
[45/46] Running all regression tests
-- Testing: 63278 tests, 8 workers --
Testing Time: 831.83s
  Skipped          :    92
  Unsupported      : 26339
  Passed           : 59197
  Expectedly Failed:    85
END 2026-12-22T06:50:42+08:00 rc=0
```
- `FAIL:` 计数 0，无 Failed 行；算术守恒 92+26339+59197+85 = 65713（gtest 展开口径）。
- 前置 44/46 步只补编了 clang 单元测试 46 个链接目标（未重编全部东西）。

## clang check-all 全量汇总（5 个版本，均 rc=0 / FAIL 0 / assertions ON）
| 版本 | Passed | Unsupported | XFAIL | Skipped | 墙钟 |
|---|---|---|---|---|---|
| 22.1.8 | 81860 | 38790 | 95 | 407 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 15m07s |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 14m10s |
