<!-- doc-class: normative -->
# 12-22 笔记 05：clang-20.1.8（Release+assertions ON）`ninja -j2 check-all` 全量结果

- build 树：`/mnt/sda2/clangdev/build/clang-20.1.8-full`（源码 `/mnt/sda2/clangdev/src/llvm-20.1.8.src`）
- 起止：2026-12-22T05:04:35 CST（启动 05:03:5x）→ 06:04:35 CST（墙钟约 1h00m）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 3h43m57s
- 日志原文（`findings/2026-12-22/evidence/clang20-check-all-journal.txt`，737 行）：
```
Ran 153 tests in 1.337s   (python bindings)
OK
[687/688] Running all regression tests
-- Testing: 76930 tests, 8 workers --
Testing Time: 1170.78s
Total Discovered Tests: 110323
  Skipped          :   365 (0.33%)
  Unsupported      : 33928 (30.75%)
  Passed           : 75928 (68.82%)
  Expectedly Failed:   102 (0.09%)
END 2026-12-22T06:04:35+08:00 rc=0
```
- `FAIL:` 计数 0；算术守恒 365+33928+75928+102 = 110323。
- 前置 687/688 步编译 LLVM unittests 与示例成功。

## clang 四版本 check-all 汇总（本机真跑，均 rc=0 / FAIL 0 / assertions ON）
| 版本 | Total | Passed | Unsupported | XFAIL | Skipped | 墙钟 |
|---|---|---|---|---|---|---|
| 22.1.8 | 121152 | 81860 | 38790 | 95 | 407 | 22m48s |
| 21.1.8 | 115315 | 78681 | 36158 | 98 | 378 | 1h02m |
| 20.1.8 | 110323 | 75928 | 33928 | 102 | 365 | ~1h00m |
| 23.1.7 | （此前 check-clang 全量 24946 Total；build 树 LLVM_BUILD_TESTS=OFF，check-llvm 需新建/补建目标；源码树含本地研究补丁故本轮暂缓） | | | | | |
