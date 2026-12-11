<!-- doc-class: normative -->
# clang 13.0.1 自构建 assertions ON 全量 check-clang：28349 条 / Failed 0（补上系统包版的两条覆盖边界）

**测于**：2026-12-10，`/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts`（本机 HP）
**被测对象 B**：`llvm-toolchain-13_13.0.1` 自构建，`Release + LLVM_ENABLE_ASSERTIONS=ON + LLVM_BUILD_TESTS=ON`，X86 后端，ninja -j8 / link -j2
**对照对象 A**（引用前轮，不重测）：系统包 `/usr/local/bin/clang-13`，`MinSizeRel + assertions OFF + 仅 X86 + 无 zlib + LLVM_BUILD_TESTS=OFF`，见 `findings/clang-13-check-clang.md`

> 本文件补的是 `clang-13-check-clang.md` 第一节明列的三条覆盖边界中的两条：
> **assertions** 与 **Clang-Unit gtest**。第三条（非 X86 后端 / zlib）本轮仍未覆盖，
> 见第九节。**两类被测对象全程分列，凡引用 14174/0 FAIL 一律注明「系统包 MinSizeRel，非本构建」。**

---

## 一、被测对象与构建性质取证

对象 B 的自证（原始命令与输出，实测 2026-12-10，来源 `assert.meta`）：
```
$ <build>/bin/llvm-config --assertion-mode --build-mode --version
ON
Release
13.0.1
```
CMakeCache 关键行原文（来源 `configure.meta`）：
```
CLANG_INCLUDE_TESTS:BOOL=ON
CMAKE_BUILD_TYPE:STRING=Release
CMAKE_CXX_COMPILER:STRING=/usr/bin/g++-11
CMAKE_C_COMPILER:STRING=/usr/bin/gcc-11
LLVM_BUILD_TESTS:BOOL=ON
LLVM_ENABLE_ASSERTIONS:BOOL=ON
LLVM_ENABLE_PROJECTS:STRING=clang
LLVM_INCLUDE_TESTS:BOOL=ON
LLVM_PARALLEL_LINK_JOBS:STRING=2
LLVM_TARGETS_TO_BUILD:STRING=X86
CMAKE_GENERATOR:INTERNAL=Ninja
```
Unit suite 配置文件 `tools/clang/test/Unit/lit.site.cfg.py` 实测：
```
config.name = 'Clang-Unit'
config.test_format = lit.formats.GoogleTest(config.llvm_build_mode, 'Tests')
```
clang 13 的 `googletest.py` 构造函数为 `__init__(self, test_sub_dirs, test_suffix, run_under = [])`，
**无 `init_shard_size` 参数**（来源 `assert-lit.meta`）——这是与 clang 15/16 的 245/237 shard 数不可比的根因（见第八节）。

对照对象 A 的断言口径（引用 `clang-13-check-clang.md:22-52`，实测于前轮，本轮不重测）：
```
$ /usr/local/bin/llvm-config --version --build-mode --assertion-mode
13.0.1 / MinSizeRel / OFF
$ strings /usr/local/lib/libclang-cpp.so.13 | grep -c "Assertion .* failed"
0
```
对象 A 有 44 条 `REQUIRES: asserts` 用例被 lit 标 Unsupported、Clang-Unit gtest **0 条**
（伪构建树 `-DLLVM_BUILD_TESTS=OFF`，lit 打印 `contained no tests`）。对象 B 正是为补这两条而建。

---

## 二、构建实测

| 项 | 值 | 来源 |
|---|---|---|
| configure 墙钟 | 23 s（rc=0，cmake 3.22.1 / ninja 1.10.1 / g++-11） | `configure.meta`，实测 2026-12-10 |
| build 墙钟 | 6105 s（≈101.8 min，rc=0，20:42:17→22:24:02） | `build.meta`，实测 2026-12-10 |
| 并行度 | `-j8`，`LLVM_PARALLEL_LINK_JOBS=2`（防 14G 内存 OOM） | `build.meta` / CMakeCache |
| 目标数 | 3957（`ninja_log_lines=3957`，末行 `[3957/3957] Linking ... LLVMExegesisTests`） | `build.meta`，实测 |
| 磁盘 | `du -sh` = 4.9G | `build.meta`，实测 |
| 构建内存峰值 | 未单独采集（本轮未装 `/usr/bin/time -v` 全程包裹）；`MAXRSS=622416 KB` 是 lit 阶段的峰值，非构建阶段 | `lit.meta`，诚实边界 |

---

## 三、汇总行原文（raw log 逐字，实测 2026-12-10）

来源 `raw-clang-13.0.1-asserts.log`（2.7 MB / 28358 行）尾段，独立 grep 复核：
```
-- Testing: 28349 tests, 8 workers --
Testing Time: 768.67s
  Skipped          :     3
  Unsupported      :  1131
  Passed           : 27189
  Expectedly Failed:    26
```
**无 `Failed` 行**。`LIT_RC=0`，`LIT_WALL_S=771`（22:24:18→22:37:09），`WALL=770.79 s`。
命令原文（`lit.meta`）：
```
/usr/bin/python3 <build>/bin/llvm-lit -j8 --no-progress-bar \
  --xunit-xml-output <session>/xunit-clang-13.0.1-asserts.xml tools/clang/test
```
运行期 `LD_LIBRARY_PATH` 未设置（不注入 GCC16 lib64）——对象 B 自带运行库，无需对象 A 那套
`-isystem/-L` 校准；这与 clang 22/23 那批因 `GLIBCXX_3.4.32` 需要注入 lib64 的情形不同。

---

## 四、Total / Passed / Failed / Unsupported / XFAIL / Skipped 表

| Total | Passed | Failed | Unsupported | XFAIL(Expectedly Failed) | Skipped |
|---|---|---|---|---|---|
| **28349** | **27189** | **0** | 1131 | 26 | 3 |

加和校验：27189 + 1131 + 26 + 3 = **28349** ✓（实测，`chain2-summary.txt`）
对照对象 A（系统包 MinSizeRel / assertions OFF，非本构建）：Total 14174 / Passed 12973 / Failed 0 /
Unsupported 1176 / XFAIL 25 / Skipped 0（`findings/clang-13-check-clang.md`，引用非重测）。
两行**不是同一被测对象**，不可相加、不可互相替代。

---

## 五、`--show-tests` 枚举数与差额解释

| 口径 | 值 | 一致 |
|---|---|---|
| `-- Testing:` 头 | 28349 | — |
| `llvm-lit --show-tests` 枚举 | 28349 | ✓ |
| xunit `SUM_tests` | 28349 | ✓ |
| xunit `testcase_nodes` 合计 | 28349 | ✓ |

差额 **0**（实测，`chain2-summary.txt` 2026-12-10T22:37:15）。
即枚举数、运行头、xunit 三口径完全对齐，无"跑了多少说不清"的问题。

---

## 六、`grep -cE` 与 xunit 三重核对

```
$ grep -cE '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' <raw log>
0
```
xunit 解析（`chain2-summary.txt`）：
```
suite Clang      tests=14174  failures=0  skipped=1131  testcase_nodes=14174
suite Clang-Unit tests=14175  failures=0  skipped=3     testcase_nodes=14175
SUM_tests=28349  SUM_failures=0  SUM_errors=0  SUM_skipped=1134
TOTAL_testcase_nodes=28349  CONTAINED_NO_TESTS=0
```
三重：raw log 的 `Failed` 行缺失 = grep 计数 0 = xunit failures/errors 0/0，三者一致（实测）。
`14174 + 14175 = 28349` ✓；`1131 + 3 = 1134 = SUM_skipped` ✓。

---

## 七、FAIL 逐条归类

**无对象，非放过**：本构建 Failed=0，故"逐条归类"没有 0 以外的对象可归。核实所用的三条命令（实测，均返回 0/缺失）：
```
grep -cE '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' <raw log>     # → 0
grep -c '^Failed' <raw log>                                # → 0（汇总行无 Failed 项）
python3 <xunit 解析> → SUM_failures=0 SUM_errors=0         # chain2-summary.txt
```
对照对象 A 曾有前两轮 124 条 FAIL，但那是伪构建树的基础设施缺失（11 个辅助工具 + zlib 开关不一致），
已逐条证伪、最终 Failed=0（`clang-13-check-clang.md`）——与对象 B 的 0 是两条独立证据链，不混用。

---

## 八、Clang-Unit

| 项 | 值 | 来源 |
|---|---|---|
| suite `Clang-Unit` tests | **14175** | xunit，实测 |
| failures / errors | 0 / 0 | xunit，实测 |
| `contained no tests` 计数 | **0** | `chain2-summary.txt`，实测 |
| unittests 二进制数 | 21（find 实测，见 `assert-lit.meta` [6]） | 实测 |
| gtest 单跑 | `CFGDominatorTree.DomTree` → `[  PASSED  ] 1 test.`，`SINGLE_RUN_RC=0` | `gtest-single.log`，实测 |

**证据文件间的不一致（诚实标注）**：交接文件 `clang-13-asserts-data-handoff.md` 曾把单跑写成
`HasNameDeathTest.DiesOnEmptyName`，但同一 session 的 `gtest-single.log` 与 `chain2-summary.txt`
实际 `PICKED_TEST=CFGDominatorTree.DomTree`（另有 `GetParents.ReturnsParentForDecl`）。
**以 raw log 为准**，本文件采用 `CFGDominatorTree.DomTree`。

**不可比性**：clang 13 的 `googletest.py` 无 `init_shard_size`（第一节取证），
故无 15/16 那种 245/237 shard 数；不可拿本轮的 14175 与那些 shard 数做"覆盖更少/更多"的推断。
`gtest-single.log` 中 6114 是 `Name` 叶子行口径，**不是** suite 总数，不可与 14175 混用。
对象 A 的 Clang-Unit 是 0 条（`LLVM_BUILD_TESTS=OFF`）——本轮把这条缺口补成 14175 条。

---

## 九、未覆盖边界（与系统包版逐维对照）

| 维度 | 对象 A（系统包 MinSizeRel） | 对象 B（本轮自构建 Release+asserts） | 本轮是否补上 |
|---|---|---|---|
| assertions | OFF（44 条 asserts-required 被 Unsupported） | **ON**（`--assertion-mode=ON`） | **已补** ✓ |
| Clang-Unit gtest | 0 条（`-DLLVM_BUILD_TESTS=OFF`） | **14175 条** | **已补** ✓ |
| 构建类型 | MinSizeRel | Release | 两者均非 Debug，无 Debug 特有检查 |
| 后端 | 仅 X86 | 仅 X86（`LLVM_TARGETS_TO_BUILD=X86`） | **仍未补**（非 X86 后端未测） |
| zlib | 无（`have_zlib` 开关不一致曾致伪 FAIL） | 同一源码树，未单独开启 | **仍未补** |
| 优化级别覆盖 | release 优化 | release 优化 | 两者同档 |

结论：三条原列边界中，**assertions 与 Clang-Unit 已由本轮补上**；
**非 X86 后端与 zlib 两条仍是明确缺口**，不在本轮范围，不声称覆盖。

---

## 十、复算入口（每条可直接粘）

```bash
# 对象 B 构建性质
/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/llvm-config --assertion-mode --build-mode --version
grep -E '^(CMAKE_BUILD_TYPE|LLVM_ENABLE_ASSERTIONS|LLVM_BUILD_TESTS|LLVM_TARGETS_TO_BUILD|CLANG_INCLUDE_TESTS)' \
  /mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/CMakeCache.txt

# 汇总行与 FAIL 计数（raw log）
S=/home/nick/.gopi/sessions/01a25b37-99de-7dc2-b394-eccc8b66cf09
tail -8 $S/raw-clang-13.0.1-asserts.log
grep -cE '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' $S/raw-clang-13.0.1-asserts.log   # → 0

# 三重核对 / 枚举数 / gtest 单跑
cat $S/chain2-summary.txt
grep 'PICKED_TEST\|PASSED' $S/gtest-single.log

# 重跑全量（如需，约 13 min）
cd /mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts
/usr/bin/python3 ./bin/llvm-lit -j8 --no-progress-bar \
  --xunit-xml-output $S/xunit-rerun.xml tools/clang/test

# 对象 A 的断言口径（引用，不重测；详见 findings/clang-13-check-clang.md）
/usr/local/bin/llvm-config --version --build-mode --assertion-mode
strings /usr/local/lib/libclang-cpp.so.13 | grep -c "Assertion .* failed"
```

---

## 数据来源清单（均为实测原始文件，勿删）

- 阶段1 build：`/home/nick/.gopi/sessions/01a25b37-99c0-70ca-b9d8-bb7316d83a78/{configure,build,assert}.meta`、`chain.state`
- 阶段2 lit：`/home/nick/.gopi/sessions/01a25b37-99de-7dc2-b394-eccc8b66cf09/{raw-clang-13.0.1-asserts.log,chain2-summary.txt,xunit-clang-13.0.1-asserts.xml,gtest-single.log,lit.meta,lit.state}`
- 原始数据交接：`findings/clang-13-asserts-data-handoff.md`（数字与本文件一致处已逐项复核；gtest 单跑名以 raw log 为准）
- 系统包对照：`findings/clang-13-check-clang.md`（引用非重测）
