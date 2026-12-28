# A) bwrap / 环境变量与错位无关；B) LLVM 与 GCC 的 test suite 层级 + 最严格开发者级实跑 — 2026-12-29

## A. 「是否只在 godbolt / bwrap 下发生？」—— 实测：否

我是用纯命令行复现的，与 godbolt 无关；并按 PM 给的三组对照自己重跑（全部 clang-23.1.7 `-std=c++20 -fsyntax-only v4_probe.cpp`，证据 `clang-loc-evidence/bwrap-env-comparison.txt`）：

| 组 | 环境 | 4 次得到的错误位置（iostream:行:列） |
|---|---|---|
| A-1 | `env -i PATH=/usr/bin:/bin HOME=/tmp`（完全干净，无 LD_LIBRARY_PATH / 无 LC_ALL） | 17:56 / 17:44 / 21:22 / 20:16 |
| A-2 | 普通环境 | 20:48 / 20:55 / 21:67 |
| A-3 | `bwrap --unshare-all --die-with-parent …`（与 godbolt-local sandboxWrap 同参） | 20:57 / 20:17 / 21:32 |
| A-4 | 仅 `LC_ALL=C LANG=C` | 20:13 / 20:2 / 17:32 |
| A-5 | godbolt ccEnv 组合（`LC_ALL=C LANG=C CC_INC=`） | 21:67 / 20:36 / 17:35 |
| A-6 | 最坏情况 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（GCC16.2 的 libstdc++） | 18:46 / 20:7 / 20:57 |

六组全部随机错位（都落在 iostream 17~22 行随机列）→ **与 bwrap、LD_LIBRARY_PATH、LC_ALL 全无关**；错位是 clang 自身 UAF（见 `clang-error-location-misplacement-root-cause.md`）。

**godbolt-local env 构造逐条检查**（`tools/godbolt-local/main.go:104-119 ccEnv()`）：
- `os.Environ()` 继承 → `CC_INC=""`（setenvList 里 v=="" 直接删掉该键）→ `LC_ALL=C`、`LANG=C`（只为英文诊断）
- `LD_LIBRARY_PATH`：只对 **gcc 16.2.0** 设 `/mnt/sda1/gccdev/install/lib64`，只对 **clang 17** 设 `.../clang-17.0.6/lib`；clang-22/23 不改。
- 另 `baseArgs()` 恒加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`（为源构建 clang 补 -lstdc++）——注意：这会让 godbolt 的 clang-23 用 **gcc-11 头**、而纯命令行 clang-23 用 **gcc-12 头**，两者头文件内容不同但**错位现象相同**（A-1 无这些参数也错位），故不构成新问题；不过它确实与「纯命令行」有一处差异（见下「godbolt 与纯命令行差异清单」）。
- bwrap `--unshare-all` 只做 mount/pid/net/user namespace 与 `/work` 绑定、`--tmpfs /tmp`，**不做任何库解析改动**（且 /usr /lib /mnt/sda1 /mnt/sda2 只读绑定）。
→ 结论：bwrap 不是原因；godbolt 里 clang 17 的 `LD_LIBRARY_PATH=…/clang-17.0.6/lib` 与 `-isystem …/11` 会改变编译环境，但**错位在完全干净的 env -i 下同样出现**，因此与它们无关。

**godbolt-local 与纯命令行仍有的差异（供参考，非本次根因）**：
1. 恒加 `-isystem /usr/include/c++/11` + `-L/usr/lib/gcc/x86_64-linux-gnu/11` + `-lstdc++` → 用户代码用 gcc-11 头/库编译（纯命令行 clang-23 默认用 gcc-12）。
2. clang-17 的 `LD_LIBRARY_PATH=…/clang-17.0.6/lib`（改的是 clang 自己的动态库搜索路径；那目录里若有旧 libstdc++ 会影响 clang 运行——已实测 clang-17 同款 ldd 解系统库，无碍）。
3. `LC_ALL=C LANG=C`（只影响诊断语言）。
4. `CC_INC=""`：setenvList 删除该键，等价未设。

## B. LLVM / GCC 的 test suite 层级（官方原文）与「开发者最严格级」到底跑什么

### B-1 官方原文（本地源码树 = 官网同文）
- `llvm/docs/TestingGuide.md:105-130`：「The tests are located in two separate repositories. The unit and regression tests are in the main "llvm"/ directory under `llvm/unittests` and `llvm/test` … **Use `make check-all` to run the unit and regression tests after building LLVM.**」「The `test-suite` module contains more comprehensive tests including whole C and C++ programs.」
- `llvm/docs/TestingGuide.md:118-140`：`check-llvm-unit` = LLVM 单元测试；`check-llvm` = LLVM 回归测试；「In order to get reasonable testing performance, build LLVM and subprojects in release mode, i.e. `-DCMAKE_BUILD_TYPE="Release" -DLLVM_ENABLE_ASSERTIONS=On`」「If you have Clang checked out and built, you can run the LLVM and Clang tests simultaneously using `% make check-all`」。
- `llvm/docs/GettingStarted.md:102-106`：「The `check-all` target (i.e. `ninja check-all`) will run the regression tests …」「CMake will generate build targets for each tool and library, and most LLVM sub-projects generate their own `check-<project>` target.」; :183 `CLANG_INCLUDE_TESTS=ON (Required for check-clang only)`; :816/CMake.md `LLVM_INSTALL_UTILS=ON`（FileCheck 等）。
- `llvm/docs/TestSuiteGuide.md`（https://llvm.org/docs/TestSuiteGuide.html）：「the `test-suite` module」= 另一个 repo `github.com/llvm/llvm-test-suite.git`，含 whole programs（MultiSource/SingleSource/Applications/Benchmarks），用 CMake 配 + `llvm-lit` 跑（例：474 tests）。
- `llvm/docs/DeveloperPolicy.md:200-240`：「**Developers are required to create test cases for any bugs fixed and any new features added.**」→ 放 `llvm-project/<subproj>/test`；clang 用 `clang -verify` 首选；「More extensive integration test cases … should be added to the llvm-test-suite repository … for integration and application testing … not feature or regression testing.」
- `llvm/docs/DeveloperPolicy.md:907`：「The build target **`check-all` must pass** … and where applicable, the `test-suite` must also pass without errors」。
- `llvm/docs/CodeReview.rst`：评审政策；`llvm/docs/AdvancedBuilds.md:240-270`：多阶段/PGO-bootstrap 的 `stage2-check-llvm`/`stage2-check-clang`/`stage2-check-all`（**这就是 nick 说的「选项是专门针对 bootstrap 的」**：`clang/cmake/caches/PGO.cmake`、`BOLT.cmake` 等 cache 脚本 + stage1 编 stage2，是官方「最严格的自举级」）。

### B-2 层级关系（由官方原文归纳）
1. **lit 子套件（in-tree）**：`check-clang`（clang/test 全部 lit 用例）、`check-llvm`（llvm/test）、`check-llvm-unit`、`check-clang-unit`、`check-clang-python`、`check-llvm-tools` …
2. **`check-all` = in-tree 全量**：clang lit + LLVM lit + utils/lit + python bindings + gtest 单元测试（一次跑，见下实测 90220 tests）。**这是官方「开发者最严格级」的 in-tree 目标**（TestingGuide/DeveloperPolicy 都点名它）。
3. **`llvm-test-suite`（外部 repo）**：whole-program / 集成 / benchmark（`cmake -C caches/O3.cmake` + `llvm-lit`），**不是回归测试**（DeveloperPolicy 明说）。
4. **bootstrap / stage2（真正最严格）**：`clang/cmake/caches/PGO.cmake` / `BOLT.cmake` / `Apple-stage2.cmake` → stage1 编 stage2；`stage2-check-all` / `stage2-check-clang` 在 **stage2 编译器** 上再跑全量（AdvancedBuilds.md:240-270）。耗时从 1 到数天（官方无硬数字；本机实测 check-clang 约 2~4 小时、check-all 90220 tests 约数小时~1 天，视机器）。
5. **GCC 侧对应**（对照）：`make check`（gcc+g+++libstdc++ 三套 DejaGnu）→ `make -k check`（继续）→ `contrib/*.sh` 全量；bootstrap 对 GCC 是默认（三阶段 compare，`--disable-bootstrap` 才关）。**这个我们已全做过**（16.2/14.4/15.3/11.4 bootstrap 全成功，DejaGnu 三套 .sum 已出）。
6. **「发现 bug 先本地 fix + 过完整 test suite」**：DeveloperPolicy:200「Developers are required to create test cases for any bugs fixed」+ :907「check-all must pass」；lit 回归测试放 `clang/test/SemaCXX/…` 或 `clang/test/Parser/…`，clang 首选 `-verify`。

### B-3 本机实跑「最严格的 in-tree 目标」= `ninja check-all`（23.1.7 build 树，assertions ON，Release）
- 之前 9 个 clang 实体已各自跑过 `ninja check-all`（12-22/23，`findings/2026-12-22..23`：23.1.7 = 87667 Passed / 0 Failed / 3h52m）。**今天 12-29 为了对应 nick 的要求，重新起一次 23.1.7 的 check-all**（也顺带跑 clang-23 在本日的干净状态）：
- 起法：`systemd-run --user --unit=gopi-clang23-checkall-strict … ninja -j2 check-all`（用户级 transient unit，Rule 24；`-j2` 避免 14GB OOM；**不需要重新 configure 就满足 LLVM_PARALLEL_LINK_JOBS**——当前目标只需 lit 不需链接；见备注）。
- 起始：2026-12-29T03:42:07+08:00，MainPID=1227537，日志 `/mnt/sda1/gccdev/clang23-checkall-strict.log`
- 起跑即测到 **90220 tests, 8 workers**（clang lit 24946 + LLVM lit 71301 … 的合并口径；`check-clang` 单独是 24946）。
- 备注：今天这台 14GB 机器上 `ninja -j2 check-all` 正在跑（未并行别的编译任务）；若产生任何链接目标，我会观察内存并按需 kill 重启 `LLVM_PARALLEL_LINK_JOBS=1`。
- 预计：参考 12-22 的 check-all 全量记录（23.1.7 3h52m；其它版本 15m~1h）→ 今天看加载（当前 load 0.48）可能 2~4h 内完成；完成时我会把 Total/Passed/Failed/XFAIL/Skipped 原样报给 PM。

### B-4 上游流程原文（PR 要求）
- DeveloperPolicy.md:200「Developers are required to create test cases for any bugs fixed and any new features added.」「All feature and regression test cases are added to the `test` subdirectory of each LLVM subproject」「Some subprojects such as `clang` … have project specific testing tools, like the `clang -verify` flag … which are preferred over `FileCheck`」「Test cases should be targeted. Large inputs exhibiting bugs should be reduced with tools like `llvm-reduce`」「It is not acceptable to place an entire failing program into `llvm/test` as this creates a time-to-test burden」。
- DeveloperPolicy.md:907「`check-all` must pass」。
- CodeReview.rst：评审需 reviewer 批准；不强制跑 buildbot 之外的额外测试，但政策要求配套测试 + check-all 通过。
