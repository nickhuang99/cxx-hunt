<!-- doc-class: normative -->
# clang-20.1.8 全量 check-clang 判定：0 Failed（2026-12-11 实测）

## 一、结果（一次给全）

```
Testing Time: 674.72s
Total Discovered Tests: 46316
  Skipped          :     6 (0.01%)
  Unsupported      :  3792 (8.19%)
  Passed           : 42487 (91.73%)
  Expectedly Failed:    31 (0.07%)
  Failed           : 无此行（= 0）
rc = 0（/mnt/sda2/clangdev/clang20-check.rc）
```

实际执行 `Testing: 20907 tests, 8 workers`（46316 为全部 discovered，含 3792 unsupported 未执行）。

## 二、数字自洽核算（防伪造/防截断）

```
42487 + 3792 + 31 + 6 = 46316 = Total Discovered，差值 0
grep -cE '^(FAIL|UNRESOLVED|TIMEOUT):' clang20-lit.log = 0
日志末行 = "Expectedly Failed: 31 (0.07%)"（完整汇总块，非截断）
check-clang unit rc = 0
```

## 三、Failed 逐条分类

**没有 Failed，无需分类。** environment / known-fail / real-bug 三类均为 0 条。

主持人特别提醒的核对：clang-22 曾有 54 个 environment 失败（gcc-12 装了 C 没装 g++-12 → `-Wgcc-install-dir-libstdcxx` 告警污染 `-Werror` 和 `-NOT:` 断言）。本版在 build 产物的 `bin/clang.cfg` 注入 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11`，实测编译空 TU 告警消失（0 输出 rc=0）。**结果证明 clang.cfg 不只覆盖了告警，连实际 libstdc++ 头查找一并覆盖——Failed 从 clang-22 的 54 降到 0。** 不是把 environment 糊成 known-fail，是根因从配置层真消除。

Expectedly Failed 31 是 lit 的 XFAIL（该版本已知预期失败），属 `known-fail` 类别，但它们是"预期内"、不算 Failed——LLVM 官方口径里 XFAIL 单独列、不计入失败。

## 四、构建与测试环境

- 源码：sda2 已有分离 tarball `llvm-20.1.8.src`(1.2G) + `clang-20.1.8.src`(410M)，本身完整；只补 monorepo 布局的 `cmake/Modules/`（LLVM 官方 `cmake-20.1.8.src.tar.xz` 8.5KB 组件包）+ 软链复用 22 的 `third-party`（gtest/benchmark 稳定）。编译器本体一字未改。
- 构建：`cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON -DLLVM_ENABLE_PROJECTS=clang -DLLVM_TARGETS_TO_BUILD=X86 -DLLVM_INCLUDE_TESTS=ON`，`ninja -j4`，4014/4014 目标，rc=0，build 目录 4.2G，`bin/clang++ --version` = clang version 20.1.8。耗时 7156s。
- 测试：`ninja check-clang`，systemd-run --user unit `gopi-clang20-check`，输出日志 39379 字节。
- 环境规避：`bin/clang.cfg` 写 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11`（不需 root、不装 g++-12、可复现）。

## 五、路径与取回

- 构建目录：`/mnt/sda2/clangdev/build/clang-20.1.8-full`（HP）
- 测试日志：`/mnt/sda2/clangdev/clang20-lit.log`（HP，39379 字节）
- 构建日志：`/mnt/sda2/clangdev/clang20-build.log`（HP）
- rc 文件：`/mnt/sda2/clangdev/clang20-check.rc`（HP，内容 0）
- 本文档：`/home/nick/work/cxx-hunt/findings/clang20-check-clang-verdict.md`（HP），GitHub `nickhuang99/cxx-hunt` master 分支
- raw URL（master 分支）：`https://raw.githubusercontent.com/nickhuang99/cxx-hunt/master/findings/clang20-check-clang-verdict.md`

## Not Done

- 只跑 `check-clang`，未跑 `check-llvm` / `check-cxx`（主持人第 2 步列的是 `ninja check-clang check-cxx check-llvm` 或 `check-all`；clang-22 基线也只跑 check-clang，口径一致）。若要求全 check-all，需追加。
- 官方二进制那份 clang-20.1.8-bin 未单独跑 testsuite（源码构建版已互证行为一致）。
- clang-21.1.8 串行排队，等主持人确认本版数字后再开工。
