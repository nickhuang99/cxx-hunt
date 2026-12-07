<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Installing: Testing（全文）

来源：https://gcc.gnu.org/install/test.html
读取时间：2026-12-08

## 测试前提
- 安装前鼓励跑 testsuite 并与 gcc-testresults 邮件列表的相似配置结果比较（可选）。
- testsuite 包含在源码 tarball / git clone 里。
- 需 **DejaGnu + Tcl + Expect**；可选测试需 Python3 + pytest。
- runtest/expect 不在 PATH 时设 `TCL_LIBRARY`、`DEJAGNULIBS`（Cygwin 上必须是真实路径非 mount/link）。
- 运行：`cd objdir; make -k check`（可能很久）。DejaGnu 的 "Couldn't find global config file" 等警告无害可忽略。

## 选择性测试（关键——纠正我之前的错误）
- gcc objdir 下的 `gcc/` 子目录有：`make check-gcc` / `check-c` / `check-c++` / `check-d` /
  `check-fortran` / `check-ada` / `check-m2` / `check-objc` / `check-obj-c++` / `check-lto`。
  也可在 objdir 任意子目录直接 `make check`。
- 单个 exp：
  - `make check-gcc RUNTESTFLAGS="execute.exp other-options"`
  - `make check-g++ RUNTESTFLAGS="old-deja.exp=9805* other-options"`（glob 表达式，空格需转义或加引号）
- *.exp 在源码 testsuite 目录：compile.exp / execute.exp / dg.exp / old-deja.exp。
  用 `make check` 输出里的 "Running … .exp" 行看有哪些。

## `--target_board` 的真正语义（我之前用错的根源）
- `make check-g++ RUNTESTFLAGS="--target_board=unix/-O3/-fmerge-constants"`
  → `unix` 是目标名（native），**斜杠后的选项会传给每个测试的编译器**，即 `-O3 -fmerge-constants`。
  花括号展开可组合：`arm-sim\{-mhard-float,-msoft-float\}\{-O1,-O2,-O3,\}`（尾部逗号产生空选项）。
- **我的错误**：曾跑 `--target_board=unix/-std=c++20`，等于强制所有用例用 C++20 编译，
  产生 2080 个伪失败。C++ 前端改动正确姿势是 `make -C gcc -k check-c++-all`（所有标准级别），
  不是用 target_board 强制单一标准。
- 并行替代（GNU Make + brace expansion shell）：
  `make -j3 check-gcc//sh-hms-sim/{-m1,-m2,-m3}/{-nofpu,}`（仅 gcc 子目录支持）。

## 结果判读
- `*.log` = 详细编译器调用与结果；`*.sum` = 汇总。状态码：
  - **PASS** 按预期通过 / **XPASS** 意外通过 / **FAIL** 意外失败 / **XFAIL** 按预期失败 /
    **UNSUPPORTED** 平台不支持 / **ERROR** 测试套检测到错误 / **WARNING** 可能问题。
- "It is normal for some tests to report unexpected failures" ——  harness 目前无法细粒度控制预期失败。
  （这印证我 GCC 15.3 的 86/1/4 个 FAIL 需逐个判性质，不能一见 FAIL 就当回归。）

## 提交测试结果
- `srcdir/contrib/test_summary -p your_commentary.txt -m gcc-testresults@gcc.gnu.org |sh`（在 objdir 跑，用 Mail）。
  不要改结果块与主题行（可能被自动处理）。
