<!-- doc-class: normative -->
# 12-22 笔记 11：clang-13.0.1-asserts（Release+assertions ON）check-all 全量结果 —— 唯一 1 FAIL 是 Go 1.24 module 模式环境问题（非 clang 缺陷）

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts`（源码 `/mnt/sda1/gccdev/clangdev/src/llvm-toolchain-13_13.0.1`，LLVM_BUILD_TESTS=ON）
- 命令：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`（unit `gopi-clang13-check-all`，MainPID 3648319）
- 起止：08:04:xx → 08:22:37 CST（约 18m）；`rc=0`（脚本末 echo；ninja 自身 FAILED exit 1，见下）；CPU 2h17m23s
- 日志：`findings/2026-12-22/evidence/clang13-check-all-journal.txt`（46 行）
```
-- Testing: 73201 tests (implied by "30115 of 73201")
Testing Time: 1106.81s
  Skipped          :    39
  Unsupported      : 20882
  Passed           : 52194
  Expectedly Failed:    85
  Failed           :     1
```
- 算术：39+20882+52194+85+1 = **73201** ✓

## 唯一 FAIL 的根因（实测）
`LLVM :: Bindings/Go/go.test` —— 脚本运行
`bin/llvm-go go=/usr/bin/go test llvm.org/llvm/bindings/go/llvm`
stderr：`go: finding module for package llvm.org/llvm/bindings/go/llvm … cannot find module providing package`
→ **Go 1.24.5 默认 module 模式**，源码目录 `/mnt/sda1/gccdev/clangdev/src/llvm-toolchain-13_13.0.1/llvm/bindings/go` 不在 GOPATH，`go test` 找模块失败（setup failed）。

**交叉验证（同一树直接跑 llvm-go，带 GO111MODULE=off）**：
```
$ cd <build> && env GO111MODULE=off LD_LIBRARY_PATH=… ./bin/llvm-go go=/usr/bin/go test llvm.org/llvm/bindings/go/llvm
ok  	llvm.org/llvm/bindings/go/llvm	0.024s      (rc=0)
```
lit 运行该 test 时会把环境变量换成自己构造的 environment（不传 GO111MODULE），故测试内失败。
→ 判定：**环境性失败（Go 1.24 module 模式），非 clang 缺陷**。

## 其余全部通过
Passed 52194，0 其他失败。

## clang check-all 全量汇总（8 个版本，assertions ON，除 1 条已证环境性外 FAIL 0）
| 版本 | Passed | Unsupported | XFAIL | Skipped | Failed | 墙钟 |
|---|---|---|---|---|---|---|
| 22.1.8 | 81860 | 38790 | 95 | 407 | 0 | 22m48s |
| 21.1.8 | 78681 | 36158 | 98 | 378 | 0 | 1h02m |
| 20.1.8 | 75928 | 33928 | 102 | 365 | 0 | ~1h00m |
| 17.0.6 | 60833 | 27800 | 85 | 355 | 0 | 15m07s |
| 16.0.6 | 59197 | 26339 | 85 | 92 | 0 | 14m10s |
| 15.0.7 | 56856 | 23315 | 87 | 91 | 0 | ~54m |
| 14.0.6 | 54560 | 22217 | 86 | 55 | 0 | 16m53s |
| 13.0.1-asserts | 52194 | 20882 | 85 | 39 | 1（环境性 Go 1.24） | ~18m |
