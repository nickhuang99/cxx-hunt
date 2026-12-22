<!-- doc-class: normative -->
# 12-23 笔记 01：clang-23.1.7（Release+assertions ON）check-all 全量结果 —— clang from-scratch 九个编译实体全部收口

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-23.1.7`（LLVM_BUILD_TESTS 原 OFF，本轮 `ninja check-all` 先补建 LLVM unittests 2108 目标；源码 `/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src` 已检查 pristine 无研究补丁）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang23-check-all`，MainPID 4018139）
- 起止：2026-12-22T18:22:53 CST → 22:15:02 CST（约 3h52m；其中编译 ~1h40m，lit `Testing Time: 1365.78s`）；`rc=0`
- 日志：`findings/2026-12-22/evidence/clang23-check-all-journal.txt`（2128 行）
```
Ran 181 tests in 1.666s     (python bindings)
OK
Testing Time: 1365.78s
Total Discovered Tests: 130104
  Skipped          :   417 (0.32%)
  Unsupported      : 41928 (32.23%)
  Passed           : 87667 (67.38%)
  Expectedly Failed:    92 (0.07%)
END 2026-12-22T22:15:02+08:00 rc=0
```
- `FAIL:` 计数 0，无 Failed 行；算术 417+41928+87667+92 = 130104 ✓。（与 12-16 的 check-clang-only 结果 24946/19106/0 独立无关，本轮为官方 check-all 全入口。）

## clang check-all 九版本全表（均 assertions ON、本机源码构建、rc=0）
| 版本 | Passed | Unsupported | XFAIL | Skipped | Failed | 墙钟 |
|---|---|---|---|---|---|---|
| 23.1.7 | 87667 | 41928 | 92 | 417 | 0 | 3h52m（含补建 2108 目标） |
| 22.1.8 | 81860 | 38790 | 95 | 407 | 0 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 0 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | 0 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 0 | 15m07s |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 0 | 14m10s |
| 15.0.7 | 56856 | 23315 | 87 | 91 | 0 | ~54m |
| 14.0.6 | 54560 | 22217 | 86 | 55 | 0 | 16m53s |
| 13.0.1-asserts | 52194 | 20882 | 85 | 39 | 1（环境性 Go 1.24） | ~18m |

## 结论
clang 侧 9 个编译实体 check-all 全量全部跑完：8 个 0 FAIL，13.0.1-asserts 的 1 FAIL 已证为 Go 1.24 module 模式环境问题。
GCC 侧 3 个 bootstrap 版本（16.2.0/14.4.0/15.3.0）顶层全量 check 也已收口（12-21/12-22）。唯一缺口：GCC 11.4.0 为系统自带包，无 from-scratch bootstrap/check 记录。
