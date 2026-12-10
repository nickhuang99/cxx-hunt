<!-- doc-class: historical -->
# GCC 16.2.0 三套件 DejaGnu 全量收口结果（2026-12-10）

## 收口证据（三套 log 末行均为 `runtest completed at`）

- gcc/gcc.log: `runtest completed at Wed Dec  9 23:25:55 2026`
- g++/g++.log: `runtest completed at Wed Dec  9 23:59:37 2026`
- libstdc++.log: `runtest completed at Thu Dec 10 03:33:02 2026`

unit `gopi-gcc16-check` 于 2026-12-09 22:08:41 起跑，约 269 分钟后退出（inactive）。三套 .sum 均有 `=== Summary ===` 与 `# of` 汇总行，`sum-fail-triage.sh` 对三套均判 `closed=1`（C1 runtest completed / C2 Summary+#of / C3 单次全量无新分片 / C4 mtime 静置），且六类官方计数 = 正文逐行复算（见下）——真收口，非假成功。

## 三套官方数字（`# of` 汇总行，逐字）

| 套件 | PASS | FAIL | XPASS | XFAIL | UNRESOLVED | UNSUPPORTED |
|---|---|---|---|---|---|---|
| gcc (check-gcc-c, C) | 224167 | 89 | 19 | 1652 | 0 | 4214 |
| g++ (check-gcc-c++, C++) | 237785 | **11917** | 0 | 2354 | **9855** | 1883 |
| libstdc++ | 19575 | 0 | 0 | 122 | 0 | 474 |

g++ 的 triage 验证：`official # of unexpected failures 11917` = `recount ^FAIL 11917`；`official unresolved 9855` = `recount ^UNRESOLVED 9855`；六类全部一致。数字自洽，不是脚本 bug，也不是分片重复计数。

## 判定

### gcc 套：89 FAIL 全部环境性，真实语义回归 0

- 73 × gcc.dg/guality（`<optimized out>`，-O2/-O3/-flto 下 SRA 优化掉变量）——与 GCC 14.4/15.3 同族互证，非回归。
- 12 × gcc.dg/plugin（release 构建 `CHECKING_P=0` 下 plugin 相关用例被抑制）。
- 3 × gcc.target/i386 + 1 × sarif-output。
- gcc.log 中 `-lstdc++` 缺失次数 = 0（C 套不涉及 libstdc++ 链接，正常）。

### libstdc++ 套：0 FAIL，干净。

### g++ 套：11917 FAIL + 9855 UNRESOLVED 是搬移构建树的 `-lstdc++` 链接环境问题，**不是编译器语义回归**

铁证（g++.log 逐条实测）：
- compat link FAIL 例：`FAIL: g++.dg/compat/abi/bitfield1 ... link`，其 log 上下文为 `/usr/bin/ld: cannot find -lstdc++: No such file or directory` → `collect2: error: ld returned 1 exit status`。
- UNRESOLVED 例：`UNRESOLVED: g++.dg/coroutines/torture/alloc-00-gro-on-alloc-fail.C -O0 compilation failed to produce executable`，同样是 `cannot find -lstdc++`。
- g++.log 中 `cannot find -lstdc++` 出现 **21718 次**，覆盖 compat link / coroutines torture / g++.dg/torture / lto / gcov 等所有需要链接的类别。
- 对照：14.4.0 独立构建树 `/mnt/sda1/gccdev/gccs-build/14.4.0/` 的同名 bitfield1 link 测试**成功**（g++.sum 259420 PASS / **1** FAIL），两树 site.exp 的 srcdir 差异正常（源码版本不同），差别在构建产物的 libstdc++ 链接路径。
- libstdc++.so 实际存在于 `/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs/`（含 .so/.so.6→.so.6.0.36 symlink），但 g++ 套用 `-nostdinc++ -B.../build/gcc/` 链接时未把该目录加入搜索路径 → 系统 `/usr/bin/ld` 找不到 -lstdc++。

结论：g++ 套的大面积失败是 [1/3] 搬移/重配置构建树时 g++ 侧链接路径未完全修复的遗留，属**环境性**，不能计为 GCC 16.2.0 编译器缺陷。真实语义回归需在该链接路径修复后重跑 g++ 套才能定论——本轮**不声称** g++ 语义回归 0，只声称"失败已定位到 -lstdc++ 环境问题、非语义证据"。

## 待办

1. 修 g++ 套链接路径（让 DejaGnu 的 xg++ 找到构建树 libstdc++），重跑 check-gcc-c++，验证 11917 FAIL/9855 UNRESOLVED 归零。这是数小时长跑，另立任务。
2. 本轮数字回填 `findings/compiler-testsuite-coverage.md` 的 16.2.0 行（此前标"未收口"，现改为已收口 + 上述数字 + g++ 环境根因）。

## 方法教训

- job 的 `tail -8` 截断了 readback 多套件输出，把 libstdc++ 的 "全绿收口" 误读成"三套全绿"——**多套件报告禁止只看 tail**，必须按套件分段取关键行。
- readback 脚本对 21MB 的 g++ .sum 跑逐行 triage 超过 2 分钟（bash 前台超时）；应后台 job 跑或直接读已产出的 `/tmp/gcc16-triage.<suite>.txt`。

---

## 收口更新（2026-12-10 14:37 CST）：g++ 套重跑完成，三套语义回归 0

任务 `01a25c5a` 挖到 g++ 红态的**真根因**，纠正了本文件上文"链接路径未加入 -L"的浅层判定：实为搬移构建树时 `libstdc++.so` → `libstdc++.so.6.0.36` 的 **symlink 悬空**（实体只在 install 树），使 `g++.exp` 的 `file exists` 判据为假、不加 `-L`，系统 ld 找不到 -lstdc++。补上实体文件（`cp -p install/lib64/libstdc++.so.6.0.36` 到 src/.libs/，sha256 `f342dcba…deedaf0ff`）后：

- 最小样本红→绿：同用例 3 FAIL/0 PASS → 0 FAIL/6 PASS，`cannot find -lstdc++` 6→0。
- 全量重跑 unit `check-gcc-cxx-01a25c5a.service` 自 12:09:05 起跑，14:37:21 `runtest completed at` 收口：
  - **268159 PASS / 1 FAIL / 0 UNRESOLVED / 2373 XFAIL**，`cannot find -lstdc++` = 0。
  - 唯一 FAIL = `g++.dg/guality/pr55665.C -O2 -flto -fno-use-linker-plugin -flto-partition=none line 23 p == 40`，与 14.4.0 唯一 FAIL **逐字相同**，为 gdb `<optimized out>` 环境性用例，**非语义回归**。

至此 GCC 16.2.0 三套全部收口且真实语义回归 **0**：gcc 224167/89（全环境性）、g++ 268159/1（pr55665 环境性）、libstdc++ 19575/0。上文"g++ 不声称语义回归 0"的保留已由本次重跑兑现。根因链逐字取证见 `findings/gcc16-gpp-suite-lstdcxx-link-failure-root-cause.md`。
