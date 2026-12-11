<!-- doc-class: normative -->
# clang-21.1.8 全量 check-clang 判定：0 Failed（2026-12-11 实测）

## 一、结果（一次给全）

```
Testing Time: 673.95s
Total Discovered Tests: 47752
  Passed           : 43261 (90.60%)
  Unsupported      :  4456 (9.33%)
  Expectedly Failed:    29 (0.06%)
  Skipped          :     6 (0.01%)
  Failed           : 无此行（lit 零失败不打印）= 0
rc = 0（/mnt/sda2/clangdev/clang21-check.rc）
unit gopi-clang21-check = inactive / Result=success（正常跑完，非被杀）
实际执行 Testing: 21934 tests, 8 workers
日志 /mnt/sda2/clangdev/clang21-lit.log = 42023 字节
```

Total 47752 落在序列预期内：clang-14=29883 → 15=31079 → 16=33262 → 20=46316 → **21=47752** → 22=49760（单调递增，21 自算占比 Passed 90.60%）。

## 二、"Failed = 0" 的三条独立判据（实测）

1. **lit 零失败行为**：汇总块无 `Failed :` 行、无 `Failed Tests (N):` 段（对照：clang-22 有 54 失败时两者都打印）。
2. **grep 严格计数**：`grep -cE '^(FAIL|UNRESOLVED|TIMEOUT|XPASS):' clang21-lit.log` = 0。
3. **算术自证**：43261 + 4456 + 29 + 6 = 47752 = Total Discovered，差值 0。

三条互相独立、同时成立 → Failed=0 是可信判定，非信息缺失。

## 三、Failed 逐条分类

**无 Failed，environment / known-fail / real-bug 三类均 0 条。** Expectedly Failed 29 是 lit 的 XFAIL（该版本已知预期失败），官方口径单独列、不计入失败。

**诊断归属（主持人特别要求）**：源码 `grep -rl gcc-install-dir-libstdcxx clang-21.1.8.src` = **0 文件命中**；测试日志里该诊断名出现 **0 次**。clang-21 的 0 Failed 与 clang.cfg 无关——该诊断是 22.1.8 才引入的，21 压根没有。clang.cfg 对 21 是多余的（同 clang-20）。

## 四、构建与测试环境

- 源码：sda2 分离 tarball `llvm-21.1.8.src`(1.3G) + `clang-21.1.8.src`(430M)，补 `cmake-21.1.8.src.tar.xz`(8.8KB) 组件包 + 软链复用 22 的 third-party。编译器本体未改。
- 构建：`cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON -DLLVM_ENABLE_PROJECTS=clang -DLLVM_TARGETS_TO_BUILD=X86 -DLLVM_INCLUDE_TESTS=ON`，`ninja -j4`，4167/4167 目标 rc=0，build 4.0G，`clang++ --version` = clang version 21.1.8，耗时 7987.7s（2h13m）。
- 测试：`ninja check-clang`，systemd unit `gopi-clang21-check`，日志 42023 字节。CPU 独占（clang-20 无 cfg 对照已结束），Testing Time 673.95s 未被抢 CPU。
- 环境规避：`bin/clang.cfg` 写 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11`（对 21 多余，但为与 20 口径一致而放）。

## 五、路径与取回

- 构建目录 `/mnt/sda2/clangdev/build/clang-21.1.8-full`（HP）
- 测试日志 `/mnt/sda2/clangdev/clang21-lit.log`（HP，42023 字节）
- 本文档 `/home/nick/work/cxx-hunt/findings/clang21-check-clang-verdict.md`（HP），GitHub `nickhuang99/cxx-hunt` master
- raw URL：`https://raw.githubusercontent.com/nickhuang99/cxx-hunt/master/findings/clang21-check-clang-verdict.md`

## Not Done

- 只跑 `check-clang`，未跑 check-llvm/check-cxx（与 clang-20/22 基线口径一致）。
- 官方二进制那份 clang-21.1.8-bin 未单独跑 testsuite（源码构建版已互证行为一致）。
- clang-22 + cfg 的 arm A（唯一有效性证据）待跑，低优先级；主持人确认因果链已由最小样本证明后不急。
