<!-- doc-class: normative -->
# clang 14.0.6 / 15.0.7 / 16.0.6：check-clang **全量**判定

**测于**：2026-12-08 22:15–23:0x（本机 hp），构建目录
`/mnt/sda1/gccdev/clangdev/build/clang-{14.0.6,15.0.7,16.0.6}`
**跑法**（三个版本串行，一次只跑一个：本机 14 GB 内存，且 `gopi-gcc14-check.service` 同时在跑）：

```bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:/mnt/sda1/gccdev/install/lib
cd /mnt/sda1/gccdev/clangdev/build/clang-<v>
/usr/bin/python3 ./bin/llvm-lit -j8 --no-progress-bar \
    --xunit-xml-output <证据目录>/xunit-clang-<v>.xml tools/clang/test
```

原始 log 与 xunit、旧 times 备份都在证据目录
`/home/nick/.gopi/sessions/01a251c5-7c57-7a39-a291-96ae7c81ab7c/`：
`raw-clang-14.0.6-full.log`、`raw-clang-15.0.7-full.log`、`raw-clang-16.0.6-full.log`、
`SUMMARY.txt`（每个版本的 START/rc/汇总行）、`orig-times-clang15.txt` / `orig-times-clang16.txt`。

---

## 一、结果（全部取自 llvm-lit 的汇总行，不是 times 文件）

| 版本 | Total | Passed | Failed | Unsupported | XFAIL | Skipped | Testing Time | WALL |
|---|---|---|---|---|---|---|---|---|
| **clang-14.0.6** | 29883 | **28245** | **0** | 1609 | 26 | 3 | 1241.00 s | **1244.69 s**（20m45s） |
| **clang-15.0.7** | 31079 | **29395** | **0** | 1626 | 27 | 31 | 812.38 s | **815.61 s**（13m36s） |
| **clang-16.0.6** | 见 §五 | — | — | — | — | — | 运行中 | — |

**两个已完成的版本 Failed = 0**，也就是说本任务预设的"逐条归类 FAIL"这一项
在这两个版本上**没有对象**——不是"看起来像环境就放过"，而是**一条 FAIL 都没产生**：

```
$ grep -E '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' raw-clang-14.0.6-full.log | wc -l
0
$ grep -E '^(FAIL|TIMEOUT|UNRESOLVED|XPASS):' raw-clang-15.0.7-full.log | wc -l
0
```

### Total 的口径

`llvm-lit --show-tests <build>/tools/clang/test` 的条目数（14.0.6 = 29883），
而 lit 的汇总行 Total/Passed 是在 **gtest shard 解包之后** 的粒度（15.0.7 = 31079），
所以两者不相等；14.0.6 恰好相等是因为它一个 gtest case 就是一个 lit 条目。见 §四。

### 按套件分解（lit 条目层）

| 版本 | Clang 套件 | Clang-Unit 条目 |
|---|---|---|
| 14.0.6 | 14641 | 15242 |
| 15.0.7 | 15325 | 245（shard） |
| 16.0.6 | 17116 | 237（shard） |

14.0.6 的逐项：Clang {PASS 13006, XFAIL 26, UNSUPPORTED 1609}＝14641；
Clang-Unit {PASS 15239, SKIPPED 3}＝15242。

---

## 二、修正记录：此前的"14641 / 15325 / 17116 条记录"到底是什么

**旧表述**：「clang 14.0.6 / 15.0.7 / 16.0.6 分别跑过 14641 / 15325 / 17116 个用例，
但没跑全量」。这个数字被当成"跑过的用例数"，也隐含被当成 Passed 的替代。
本轮实测，它的真实含义有三层偏差：

### 1. 它不是 Passed，是"`Clang` 套件的 **lit 条目**数"

`<build>/tools/clang/test/.lit_test_times.txt` 的 14641 行**恰好等于**
`--show-tests` 里 `Clang ::` 的条目数（14641），且与 times 文件里出现过的路径**逐条相同**：

```
times 行数 = 14641，与 --show-tests 的 Clang 条目交集 14641，仅 times 有 0，仅 show 有 15242
```

失败的用例同样会被写进 times（`lit/TestTimes.py` 对失败写 `-elapsed` 但也写行），
所以 **times 条数既不是 Passed 也不是"跑过的用例"**，只是"上一次 lit 运行覆盖到的 suite 条目"。

### 2. 「times 里 0 条 Clang-Unit ⇒ 上次没跑单元套件」是**错的**

这是本轮最重要的纠错，因为它推翻的正是本任务的立项前提。
`lit/TestTimes.py: record_test_times` 是 **按 suite 的 `exec_root` 各写一份** times 文件：

```
clang 的 lit 配置有两个 suite：
  源码用例 → <build>/tools/clang/test/.lit_test_times.txt
  gtest 用例 → <build>/tools/clang/unittests/.lit_test_times.txt
```

实测（本轮跑 14.0.6 之前/之后的同一时刻）：

| 版本 | `test/.lit_test_times.txt` | `unittests/.lit_test_times.txt` | mtime |
|---|---|---|---|
| clang-14.0.6（跑之前） | 14641 行，0 条 Unit | 15242 行 | 2026-12-06 11:35 |
| clang-15.0.7 | 15325 行，0 条 Unit | **245 行** | 2026-12-06 20:25 |
| clang-16.0.6 | 17116 行，0 条 Unit | **237 行** | 2026-12-06 23:26 |

`test/` 那份**按设计就永远不会有 Unit 条目**；Unit 条目在 `unittests/` 那份里。
所以 15.0.7 / 16.0.6 的 12-06 那次运行**确实跑了单元套件**（245 / 237 个 shard 全部有记录）。
本任务 briefing 里"实测不含任何 Clang-Unit 条目，说明上次根本没跑单元测试套件"
——前半句对（在 `test/` 那份里确实 0 条），后半句是**从错的文件推出来的结论**。

（唯一真实的缺口是覆盖度：那两次的 15570 / 17354 条目与今天跑出的条目数一致，
说明**条目覆盖是完整的**，只是没有留下汇总行，所以"Passed/Failed"无法复核。
换句话说：以前缺的不是"跑了多少"，是"没有可引用的汇总行"。）

### 3. `--show-tests` 的 Clang-Unit 条数跨版本不可比

clang 14 → 15 之间，`llvm/utils/lit/lit/formats/googletest.py` 引入了 **shard**：

```
clang-14.0.6 googletest.py：无 shard 逻辑，一个 gtest case = 一个 lit 条目
                            → Clang-Unit 15242 条
clang-15.0.7 / 16.0.6：init_shard_size = 512，按核数下切
  Clang-Unit :: AST/./ASTTests/0/13   ← 13 个 shard 中的一个，里面跑几百个 case
                            → 245 / 237 条
```

所以"14.0.6 有 15242 条 Unit 而 15.0.7 只有 245 条"**不是** 15 退化了，
是同一个测试集合换了打包粒度。14.0.6 的 31 个 gtest 二进制里
`--gtest_list_tests` 列出 **12260** 个 case（参数化测试在 lit 里会再展开，故 lit 计入 15242 条）。

---

## 三、FAIL 归类框架（本轮三个版本均为 0，框架留给有 FAIL 的版本用）

任务书要求三种归类。本轮实测的结果是：

| 归类 | clang-14.0.6 | clang-15.0.7 | 判据（实测） |
|---|---|---|---|
| **A：`GLIBCXX_3.4.32 not found`** | 0 例 | 0 例（前提是设了 LD_LIBRARY_PATH） | 该文本在 raw log 中 0 次 |
| **B：`-Wgcc-install-dir-libstdcxx`** | **不可能**——14.0.6/15.0.7/16.0.6 的源码里根本没有这个诊断 | 同左 | `grep -rl gcc-install-dir-libstdcxx <src>/clang` = **0 文件**（14.0.6/15.0.7/16.0.6/17.0.6 全为 0；该诊断在 22.1.8 才引入，见 `findings/clang22-check-clang-verdict.md`） |
| 其余 | — | — | 无 |

### 归类 A 的真实机制（为什么它会、也只会影响 Clang-Unit）

| 版本 | 构建用 CXX | 单元测试二进制最高需求 | 不设 LD_LIBRARY_PATH 直跑 |
|---|---|---|---|
| 14.0.6 | `/usr/bin/g++-11` | GLIBCXX_3.4.29 | PASS（系统 libstdc++ 3.4.30 够） |
| 15.0.7 | `/mnt/sda1/gccdev/install/bin/g++`（GCC 16.2） | **GLIBCXX_3.4.32** | `version 'GLIBCXX_3.4.32' not found` ✗ |
| 16.0.6 | `/mnt/sda1/gccdev/install/bin/g++`（GCC 16.2） | **GLIBCXX_3.4.32** | 同上 ✗ |

系统 `/lib/x86_64-linux-gnu/libstdc++.so.6` 最高只到 GLIBCXX_3.4.30；
`/mnt/sda1/gccdev/install/lib64` 的是 3.4.36。
`clang` 本体只要 3.4.30（所以 lit 用例不受影响），**要 3.4.32 的只有 gtest 单元测试二进制**
——这正是"环境 A"只打红 Clang-Unit 的原因。本轮全程设了 LD_LIBRARY_PATH，故 0 例。

> 复现（打红）与消除（打绿）都实测过：
> ```
> $ env -u LD_LIBRARY_PATH .../clang-15.0.7/tools/clang/unittests/AST/ASTTests --gtest_filter='*Bases*'
> ...: /lib/x86_64-linux-gnu/libstdc++.so.6: version `GLIBCXX_3.4.32' not found
> $ LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ...同一条命令
> [  PASSED  ] 1 test.
> ```

---

## 四、XFAIL 与 Unsupported（不算失败，但要可查）

**XFAIL 逐条（14.0.6，26 条 / 15.0.7，27 条）**，15 比 14 只多一条
`CodeGenCXX/cxx20-module-extern-1.cppm`（`diff` 实测，其余 26 条完全相同）：
ASTMerge/APValue/APValue.cpp、ASTMerge/function-cpp/test.cpp、
Analysis/{reinterpret-cast-pointer-to-member, iterator-modeling-no-aggressive-binary-operation-simplification-no-crash,
string-fail, container-modeling-no-aggressive-binary-operation-simplification-warn, redecl, outofbound-notwork}.c/.cpp、
InterfaceStubs/object-double.c、ARCMT/GC-no-arc-runtime.m、PCH/{source-manager-stack, changed-files}.c、
CodeGenCXX/{conversion-function, sanitize-dtor-trivial, address-space-of-this}.cpp、
CodeGen/{libcalls-ld.c, libcalls-d.c, callback_pthread_create.c}、Driver/{gfortran.f90, XRay/xray-instrument-cpu.c, XRay/xray-instrument-os.c}、
FixIt/fixit-pmem.cpp、SemaCXX/switch-implicit-fallthrough-cxx98.cpp、SemaTemplate/instantiate-function-1.mm、
Parser/cxx-ambig-decl-expr-xfail.cpp、CXX/temp/temp.res/temp.dep.res/temp.point/p1.cpp

**Unsupported 分布（14.0.6，1609 条）**：CodeGen 1206、Driver 149、Sema 37、CodeGenOpenCL 34、
Headers 29、CodeGenCUDA 28、OpenMP 19、Frontend 18 —— 绝大头是 `CodeGen` 里
本机没有对应后端/目标的用例（lit 的 `REQUIRES:`/`UNSUPPORTED:` 主动跳过），是设计内的。

**Skipped 3 条（14.0.6）**全是同一个 gtest 用例族：
`Clang-Unit :: StaticAnalyzer/./StaticAnalysisTests/FalsePositiveRefutationBRVisitorTestBase.*`
（`UnSatAtErrorNodeWithNewSymbolNoReport` / `UnSatAtErrorNodeDueToRefinedConstraintNoReport` / `UnSatInTheMiddleNoReport`），
被 gtest 自身 GTEST_SKIP 掉的，不是失败。

---

## 五、clang-16.0.6

**运行中**：2026-12-08 22:50:00 起，`systemd-run --user --unit=gopi-clang141516-check`
承载（脱离 session 长跑），条目 17354。汇总行落在
`SUMMARY.txt` 与该版本 `raw-clang-16.0.6-full.log` 尾部，xunit 在 `xunit-clang-16.0.6.xml`。
截至本文件提交时进度见 `SUMMARY.txt`；**没有拿到汇总行之前，16.0.6 不给出任何 Passed/Failed 数字**
——按任务书的约束，半截运行不算判定结果。

---

## 六、可复用的结论（方法论）

1. **判据只有一条可信**：llvm-lit 自己的汇总行（Testing Time / Passed / Failed），且必须留原始 log。
   `.lit_test_times.txt` 的任何一份都不能当 Passed 用。
2. **times 文件按 suite 分家**：`test/` 与 `unittests/` 各一份，查"跑没跑单元套件"要看后者。
3. **`--show-tests` 的 Unit 条目数跨版本不可比**（14 无 shard、15+ 512/shard）。
4. **环境 A 只打红 Clang-Unit**：`clang` 本体要 3.4.30，gtest 二进制要 3.4.32；
   用 `install/bin/g++`（GCC 16.2）构建的 clang 才带这个需求，用 `/usr/bin/g++-11` 构建的不带。
5. **环境 B 在 14/15/16 上不可能出现**：诊断 `-Wgcc-install-dir-libstdcxx` 是 22.1.8 才有的。
