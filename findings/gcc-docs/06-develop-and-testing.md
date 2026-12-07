<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Development Plan / Testing (install) / Testsuites

来源：
- https://gcc.gnu.org/develop.html
- https://gcc.gnu.org/install/test.html
- https://gcc.gnu.org/onlinedocs/gccint/Testsuites.html
读取时间：2026-12-08

## 1. Development Plan（develop.html）
### 开发阶段
- main branch 分三个阶段（ GCC 4.4 起 Stage 2 废弃，改为延长 feature-driven Stage 1）：
  - **Stage 1**：任何改动都可以，major changes 从 branch 合并；feature driven，至少 4 个月。
  - **Stage 2**：自 GCC 4.4 起废弃。
  - **Stage 3**：两个月，只允许修 bug 或不需要改编译器其它部分的新 port；不许引入新功能。
  - **Stage 4**：只允许修 regression；其它重要 bug（wrong-code / rejects-valid / build 问题）也可修，
    但_extra care_不要引入新回归；持续到下一轮 Stage 1 开启。release branch 同样约束。
- 大改动必须在 branch 上做，合并前要在**三个不同微处理器系列的 target 上验证**：
  bootstrap + 无新回归（可用 simulator）。
- Patch Reversion：若补丁在任何 Steering Committee 认为重要的 target 上引入回归，
  报告给原作者 → 48 小时无回复 → 两个有写权限者同意 → 可 revert；原作者可向 Steering Committee 申诉。

### 版本号方案（GCC 5+）
- 每次 release bump major version。
- `5.0.0 (experimental)` = stage 1-3 活跃开发；`5.0.1 (experimental)` = stage 4 稳定期；
  `5.0.1 (prerelease)` = release branch 后；`5.1.0` = 首个 release。
- **我的 master = BASE-VER 17.0.0 / DEV-PHASE experimental / DATESTAMP 20261206
  → 对应 17 开发周期的 stage 1-3（活跃开发期）。**

## 2. Installing GCC: Testing（install/test.html，全文读完）
### 前置
- 测试套件在源码 tarball 里；需要 **DejaGnu / Tcl / Expect** 已安装；可选 Python3 + pytest。
- 若 runtest/expect 不在 PATH，设 `TCL_LIBRARY`、`DEJAGNULIBS`。

### 怎么跑
```
cd objdir; make -k check                  # 全套
make check-gcc / check-c / check-c++ / check-fortran / ...   # 指定语言
make check-g++ RUNTESTFLAGS="old-deja.exp=9805* other-options"  # 指定文件
make check-gcc RUNTESTFLAGS="execute.exp other-options"
```
- `*.exp` 在源码 testsuite 目录，重要有 compile.exp / execute.exp / dg.exp / old-deja.exp。

### `--target_board`（关键——deepseek 踩的坑）
- 语法：`make check-g++ RUNTESTFLAGS="--target_board=unix/-O3/-fmerge-constants"`
  → "unix" 是 native target 名，斜杠后是**传给每个测试的编译选项**。
- 花括号展开可一次跑多组合：`unix/-Wextra\{-O3,-fno-strength\}\{-fomit-frame,\}`
- **教训**：deepseek 用 `--target_board=unix/-std=c++20` 会把 `-std=c++20` 强加给所有测试，
  包括那些本身指定 `-std=c++98` 的用例，产生 2080 个伪失败。
  正确做法是用 `make -C gcc -k check-c++-all`（contribute.html 要求 C++ 前端改动的测试），
  它会在所有标准一致性级别跑，而不是单一强加的标准。

### 结果解读（*.sum / *.log）
- .log 详细、.sum 汇总；状态码：PASS / XPASS / FAIL / XFAIL / UNSUPPORTED / ERROR / WARNING。
- "It is normal for some tests to report unexpected failures." —— 但这不能拿来给真 regression 开脱，
  要用 gcc-testresults 对照。

### 提交测试结果
- `srcdir/contrib/test_summary -p your_commentary.txt -m gcc-testresults@gcc.gnu.org |sh`

## 3. Internals 第 6 章 Testsuites（正文首页）
- GCC 含多个 testsuite；大多数 runtime library 和 front end 都有。
- **"Currently only the C language testsuites are documented here; FIXME: document the others."**
  → 官方承认 C++ testsuite 文档缺失，需看各 testsuite 目录 README。
- 子节：Idioms Used in Testsuite Code / Directives used within DejaGnu tests /
  Ada / C Language Testsuites / LTO / gcov / PGO / binary compatibility /
  torture testing / GIMPLE passes / RTL passes。

## 与本项目直接相关的结论
1. deepseek 的 `--target_board=unix/-std=c++20` 是**错误方法**，会产生 2080 伪失败（已在本会话早前实测确认）。
2. 正确命令：`make -C gcc -k check-c++-all`（从构建树顶层，所有标准级别）。
3. 我的补丁若提交，必须跑 `make bootstrap` + `make -k check` + `make -C gcc -k check-c++-all`。
4. master 处于 stage 1-3（活跃开发），此时允许 bug fix，符合我要修 PR102624 的时机。
