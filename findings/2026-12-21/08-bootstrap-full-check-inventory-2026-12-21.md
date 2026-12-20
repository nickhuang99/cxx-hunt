<!-- doc-class: normative -->
# 12-21 笔记 08：编译器 bootstrap + 官方完整测试 —— 官方定义与现状盘点（操作员「立刻全力搞清楚」第一步）

> 操作员 12-21 指示：搞清「所有版本的编译器，有没有真的做 bootstrap 编译安装之后的、认认真真且完整的测试」。
> 本文件先做两件事：① 从**官方 contributor 文档**摘出「bootstrap + 完整 testsuite」的官方定义与通过判据；
> ② **实测盘点**本机 13 个编译器构建（4 GCC + 9 clang）各自做过什么、证据在哪。
> **本文件只盘点，不新建任务、不夸大**；执行计划见 §五。

## 一、官方文档的「定义与通过判据」（逐条，附出处）

### GCC
- **contribute.html「Testing Patches / Which tests to perform」**（https://gcc.gnu.org/contribute.html）：
  > "If your change is to code that is not in a front end, or is to the C or C++ front ends, you must perform a **complete build of GCC and the runtime libraries** included with it, on at least one target. **You must bootstrap all default languages, not just C and C++, and run all testsuites.**"
  > "For a normal native configuration, running **`make bootstrap`** ... **`make -k check`** from the **top level** of the GCC build tree (not the gcc subdirectory) will accomplish this."
  > "**If your change is to the C++ front end, you need to run the C++ testsuite in all standard conformance levels. For a normal native configuration, running `make -C gcc -k check-c++-all` from the top level of the GCC build tree will accomplish this.**"
- **install/test.html（Installing GCC: Testing）**（https://gcc.gnu.org/install/test.html）：
  > "you can run the testsuite (which may take a long time): `cd objdir; make -k check`"
  > "the result of running the testsuite are various `*.sum` and `*.log` files in the testsuite subdirectories. The `*.log` files contain a detailed log ... the `*.sum` files summarize the results."
  > 选择性目标：`make check-gcc` / `make check-c` / `make check-c++` ...（gcc 子目录）;
  > 它明说测试是"optional"（"Before you install GCC, we encourage you to run the testsuites"）——**但对 contributor 而言 contribute.html 是强制的**。
- **install/build.html**：
  > "For a native build, the **default** configuration is to perform a **3-stage bootstrap** of the compiler when 'make' is invoked. ... It can be disabled with the `--disable-bootstrap` parameter to 'configure', but bootstrapping is **suggested because the compiler will be tested more completely**..."
  > 4 步：build tools → 3-stage bootstrap → **Perform a comparison test of the stage2 and stage3 compilers** → build runtime libraries with stage3。
- **通过判据（官方口径合起来）**：① `make` 走 3-stage bootstrap 且 stage2/stage3 比较通过（`Comparison successful`）；② 顶层 `make -k check` 跑**全部**默认语言 + 运行时库 testsuite；③ C++ 前端改动还要 `make -C gcc -k check-c++-all`（全部标准档 c++98/11/14/17/20/…）；
  ④ 看 `# of unexpected failures`（与基线比，不能有新回归）；官方同时说「与 gcc-testresults 上类似配置的结果比较」。

### LLVM / Clang
- **TestingGuide（https://llvm.org/docs/TestingGuide.html）**：
  > "The unit tests and regression tests are contained inside the LLVM repository itself under `llvm/unittests` and `llvm/test` and are **expected to always pass**. They should be run before every commit."
  > "Use **`make check-all`** to run the **unit and regression tests** after building LLVM."（`check-llvm-unit` / `check-llvm` / 有 clang 时 `make check-all` = LLVM + Clang 测试同时跑）
  > "In order to get reasonable testing performance, build LLVM and subprojects in release mode, i.e. `-DCMAKE_BUILD_TYPE="Release" -DLLVM_ENABLE_ASSERTIONS=On`" ← **官方明说 assertions ON 是测试用的合理配置**
  > 另有 **test-suite**（whole programs，另一个 repo，nightly）与 **debuginfo-tests**（cross-project-tests）——**本机从未跑过 test-suite**。
- **Contributing（https://llvm.org/docs/Contributing.html）**：提交 patch 前要跑相关测试（lit），并附上测试更新（该页为流程/评审要求，测试判据以 TestingGuide 为准）。
- **通过判据**：`check-all`（= check-llvm + check-clang [+ check-llvm-unit]）**0 FAIL**（Expectedly Failed/XFAIL 与 Unsupported 不计）；Release + **assertions ON**；lit 汇总行无 `Failed` 行。

## 二、现状盘点：13 个编译器实体（全部本机实测，非记忆）

### 表 A —— GCC（4 套）

| 版本 | 源码/构建树 | **真 bootstrap？**（config.status + stage + Comparison） | 跑过哪些套件（.sum 实测） | 是否「完整」 |
|---|---|---|---|---|
| **16.2.0**（install 树 `/mnt/sda1/gccdev/install`，prefix 旧值） | `gccs-build/16.2.0-bootstrap`（`--enable-languages=c,c++ **--disable-bootstrap**` 注：见下） | ❌ **disable-bootstrap**（`build/config.status`: `--disable-bootstrap`）。这一套是单 stage | check-gcc-c 224167 PASS / 89 FAIL、check-gcc-c++ 268159 PASS / 1 FAIL / 0 UNRESOLVED、libstdc++ 19575 PASS / 0 FAIL（`.sum` 在 `build/`，已收口） | **部分**：套件跑了（C/C++/libstdc++），但非 bootstrap 构建 |
| **16.2.0-bootstrap**（`gccs-install/16.2.0-bootstrap`） | `gccs-build/16.2.0-bootstrap`（`--enable-languages=c,c++,lto` 不带 `--disable-bootstrap`） | ✅ **bootstrap 完成**：`stage_final=stage3`、`compare` 文件 10B、journal `gcc-162-bootstrap.service: Consumed 17h42m`、`gcc/cc1plus` 存在 | ❌ **只跑了 `make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"`** → g++.sum **1215 PASS / 0 FAIL / 32 UNSUPPORTED**（`gcc/testsuite/g++/g++.sum`，Dec 16 06:55，log 里 `Running .../g++.dg/dg.exp ...` 只有 dg.exp） | ❌ **不完整**：只测了 cpp23 一个子目录的 dg.exp，**远非 `check-c++-all`**，也没跑 gcc/libstdc++ |
| **14.4.0**（`gccs-install/14.4.0`） | `gccs-build/14.4.0`（`--disable-bootstrap`，单 stage） | ❌ disable-bootstrap | check-gcc-c 197990 PASS / 91 FAIL、check-gcc-c++ 259420 PASS / 1 FAIL、libstdc++ 19562 PASS / 0 FAIL（`gccs-build/14.4.0`，已收口） | **部分**（非 bootstrap 构建） |
| **14.4.0-bootstrap** | `gccs-build/14.4.0-bootstrap`（带 bootstrap，lto） | ✅ **stage3 + `Comparison successful.`**（build.log） | ❌ 只跑 cpp23 dg.exp：g++.sum **4101 PASS / 0 FAIL** | ❌ **不完整** |
| **15.3.0**（`gccs-install/15.3.0`） | `gccs-build/15.3.0`（`--disable-bootstrap`） | ❌ disable-bootstrap | check-gcc-c 209377/86、check-gcc-c++ 243589/1（**注意：最终值在 `g++.sum.sep`；`g++.sum` 已缩成 4766 PASS 的 cpp23 子集**）、libstdc++ 20153/4 | **部分**（非 bootstrap） |
| **15.3.0-bootstrap** | `gccs-build/15.3.0-bootstrap` | ✅ stage3 + Comparison successful | ❌ 只跑 cpp23 dg.exp：4766 PASS / 0 FAIL | ❌ 不完整 |
| **15.3.0-checkcxxall**（脏树：`gcc-15.3.0-clean` + 129335 patch） | `gccs-build/15.3.0-checkcxxall`（`--enable-languages=c,c++,lto` **无** `--disable-bootstrap`；build.log 有 `Comparison successful.`） | ✅ bootstrap（stage3） | ✅ **`check-c++-all` 全量**：g++.sum **482961 PASS / 1 FAIL（guality pr55665）/ 2 UNRESOLVED（pr36648）/ 4880 XFAIL / 16210 UNSUPPORTED** | 只测了 C++ 前端全档（官方对 C++ 前端改动的完整要求就这一条）；**没跑 gcc / libstdc++ 套件** |
| **11.4.0**（系统 `/usr/bin/g++-11`） | 系统包 | — 无 bootstrap（发行版包） | ❌ 未跑任何套件 | ❌ 未测 |

**GCC 盘点要点**：
- 真 bootstrap 过的有 4 棵：`16.2.0-bootstrap`、`14.4.0-bootstrap`、`15.3.0-bootstrap`、`15.3.0-checkcxxall`（前 3 棵 bootstrap 后**只跑了 cpp23 dg.exp**，不完整；第 4 棵是干净的 15.3.0+补丁树，跑了 `check-c++-all` 全量但只 C++ 前端）。
- `--enable-languages=c,c++,lto` = 官方「bootstrap all default languages」的**子集**（没 a（Ada）/d/fortran/go/objc/obj-c++/m2），因为我们只装了宿主需要的；**如实标注：不是官方字面要求的「all default languages」**。
- 系统 gcc 11.4.0 无 bootstrap（发行版包）。

### 表 B —— LLVM/Clang（9 个源码构建，全部 assertions ON）

| 版本 | 构建目录 | CMake 关键开关（实测 CMakeCache） | 跑过什么 | 结果 |
|---|---|---|---|---|
| 13.0.1（asserts） | `clangdev/build/clang-13.0.1-asserts` | Release / ASSERTIONS=ON / BUILD_TESTS=ON | ✅ check-clang 全量 + **Clang-Unit** | Total 28349 / Passed 27189 / **Failed 0** / Unsup 1131 / XFAIL 26 / Skipped 3 |
| 13.0.1（系统包 MinSizeRel） | `/usr/local` | — | check-clang（无 unit） | 14174 / 12973 / **0 FAIL** |
| 14.0.6 | `clangdev/build/clang-14.0.6` | Release / ASSERTIONS=ON / BUILD_TESTS=ON | ✅ check-clang 全量 | 29883 / 28245 / **0 FAIL** |
| 15.0.7 | `clangdev/build/clang-15.0.7` | Release / ASSERTIONS=ON / BUILD_TESTS=ON | ✅ check-clang 全量 | 31079 / 29395 / **0 FAIL** |
| 16.0.6 | `clangdev/build/clang-16.0.6` | Release / ASSERTIONS=ON / BUILD_TESTS=ON | ✅ check-clang 全量 | 33262 / 30316 / **0 FAIL** |
| 17.0.6 | `clangdev/build/clang-17.0.6` | Release / ASSERTIONS=ON / BUILD_TESTS=ON | ✅ check-clang 全量（加 GCC16 lib64 后重跑） | 31018 Passed / **0 FAIL** |
| 20.1.8 | `sda2/clangdev/build/clang-20.1.8-full` | Release / ASSERTIONS=ON / **BUILD_TESTS=OFF** | ✅ check-clang 全量（无 Clang-Unit） | 46316 / 42487 / **0 FAIL** |
| 21.1.8 | `sda2/clangdev/build/clang-21.1.8-full` | Release / ASSERTIONS=ON / BUILD_TESTS=OFF | ✅ check-clang 全量 | 47752 / 43261 / **0 FAIL** |
| 22.1.8 | `sda2/clangdev/build/clang-22.1.8` | Release / ASSERTIONS=ON / BUILD_TESTS=OFF | ✅ check-clang 全量（装 g++-12 后） | 49760 / 44558 / **0 FAIL** |
| 23.1.7（pristine） | `clangdev/build/clang-23.1.7` | Release / ASSERTIONS=ON / **BUILD_TESTS=OFF** | ✅ check-clang 全量（24946，补建 15 工具后） | 24946 / 19106 / **0 FAIL**（12-15 最终） |

**Clang 盘点要点**：
- **check-clang 全量：9/9 跑完、全 0 FAIL**（clang 13 两个实体各一份；20/21/22/23 因 `BUILD_TESTS=OFF` 无 Clang-Unit）。
- **`check-llvm` / `check-all` / `check-llvm-unit`：一个都没跑过**（`grep` 全仓 = 0；20/21/22/23 的 `LLVM_BUILD_TESTS=OFF` 意味着连 llvm 单元测试目标都没有；13-17 的 BUILD_TESTS=ON 但只跑了 clang 部分）。
- **LLVM test-suite（whole programs/nightly）从未跑**（不在本机）。
- clang 是源码构建、`-DLLVM_ENABLE_ASSERTIONS=On`——符合官方 TestingGuide 的推荐配置；**但「完整」应为 `check-all` 而非只 `check-clang`** → 当前口径是「check-clang 完整，check-llvm 未跑」。

## 三、诚实结论（一句话）

**没有一个编译器实体达到「官方 contributor 级完整测试」**：
- GCC：最多到「bootstrap 完成 + 一个语言/一个套件」（16.2/14.4/15.3 bootstrap 树只跑了 cpp23 子集；15.3.0-checkcxxall 跑了 check-c++-all 全量但只 C++ 前端套件，且树带研究补丁）。
- Clang：check-clang 全量 9/9 全绿，但 check-llvm / check-all / test-suite 从未跑。

## 四、缺口清单（按官方判据逐项）
1. GCC 16.2.0-bootstrap / 14.4.0-bootstrap / 15.3.0-bootstrap：**bootstrap 后只跑 cpp23 dg.exp** → 缺 `make -k check`（或至少 gcc+libstdc++ 套件）。
2. GCC 15.3.0-checkcxxall：已跑 check-c++-all；缺 `check-gcc` / `check-target-libstdc++-v3`（且树是 `gcc-15.3.0-clean`+129335 补丁，非纯上游）。
3. GCC 16.2.0（原 disable-bootstrap 树）与 14.4.0（disable-bootstrap）、15.3.0（disable-bootstrap）：套件全，但**构建非 bootstrap**；系统 gcc 11.4.0 未跑任何套件。
4. Clang 9 个：**check-llvm / check-all 未跑**；20/21/22/23 的 `LLVM_BUILD_TESTS=OFF` 需重新以 ON 配置才能有 Clang-Unit / LLVM 单元测试。
5. LLVM test-suite（whole programs）与 debuginfo-tests 从未跑（需另 clone）。
6. GCC 「all default languages」按官方字面未满足（只 c,c++,lto）。

## 五、建议的执行计划（按官方文档，先 1 个版本实跑；一天 1-2 个版本）

**优先级（理由：先补「真 bootstrap + 官方全量」的最大缺口，且用干净树）**
1. **第 1 个（现在就能起）**：`16.2.0-bootstrap` 树已经是 stage3 bootstrap 完成、install 完成 → 直接跑
   `cd /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap && make -k check`（顶层，含 gcc/g++/libstdc++ 全部已配置语言套件；预计数小时）
   → 收口看 `gcc/testsuite/gcc/gcc.sum`、`gcc/testsuite/g++/g++.sum`、`x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum` 的 `# of unexpected failures`。
   *(注：make -k check 用的是 stage3 编译器，即 bootstrap 后的产物——符合官方「逐套件完整」)*
2. 第 2 个：`14.4.0-bootstrap` 同上 `make -k check`；第 3 个 `15.3.0-bootstrap` 同上。三棵都是干净上游源码的 bootstrap 树。
3. GCC 侧另跑 `15.3.0-checkcxxall` 树的 `check-gcc` / `libstdc++`（补全语言套件）——可选，优先级低于 1-3。
4. **Clang 侧**：先选 **22.1.8**（已有 g++-12、check-clang 0 FAIL、49760）以 `LLVM_BUILD_TESTS=ON` 重配（或增量配置）→ `ninja check-all`（LLVM 回归 + 单元 + Clang 全部）；预计数小时 + 需重编 gtest 目标（本机 14GB 内存必须 `-j1/-j2`，之前 OOM 教训）。
5. Clang 20/21/23 同法随后；13-17 已有 BUILD_TESTS=ON，可直接试 `ninja check-llvm`。
6. LLVM test-suite 另 clone 后再说（重，非必需先做）。

**时间预算**：按操作员「一天 1-2 个版本就好，不要跳测试」执行；本文件 §三 的缺口是真实数字，不编造已完成。

## 六、复算（本盘点每条数字的出处）
```
# GCC 每棵树的 bootstrap 证据
for d in 14.4.0-bootstrap 15.3.0-bootstrap 16.2.0-bootstrap 15.3.0-checkcxxall; do
  B=/mnt/sda1/gccdev/gccs-build/$d; echo "== $d"; cat $B/stage_final; grep -m1 Comparison $B/build.log 2>/dev/null; done
# GCC 各 .sum 的官方汇总行
grep -E '^# of' /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap/gcc/testsuite/g++/g++.sum
grep -E '^# of' /mnt/sda1/gccdev/build/gcc/testsuite/gcc/gcc.sum /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum /mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum
# clang 的 CMake 开关
grep -E 'LLVM_ENABLE_ASSERTIONS|LLVM_BUILD_TESTS|CMAKE_BUILD_TYPE' <build>/CMakeCache.txt
# 有没有跑过 check-llvm（应为 0）
grep -rl 'check-llvm\|check-all' /home/nick/work/cxx-hunt/findings/ | wc -l   # 只出现在"未跑"的说明里
```

---
## 七、已开始实跑（2026-12-21 22:04 起）
- unit `gopi-gcc162-bootstrap-check`（systemd user transient，active，MainPID 785088），脚本 `/mnt/sda1/gccdev/run-gcc162-bootstrap-check.sh`：`cd /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap && make -j4 -k check`（顶层，官方 install/test.html 语法；bootstrap 树 install 已完成的 stage3 编译器）。
- 22:04 首次读回：`gcc/testsuite/gcc/gcc.sum` 已生成 38731 B、`^PASS:` 430 且增长中；`g++` .sum 旧（cpp23-only 1215 PASS）已改名为 `g++.sum.cpp23only` 备份，等新跑。
- 监视：job-1 每 60 s 等 unit 退出，退出时打印 `ExecMainStatus/ActiveState/Result` + 三份 .sum 的 `# of` 汇总行与 FAIL 计数。
