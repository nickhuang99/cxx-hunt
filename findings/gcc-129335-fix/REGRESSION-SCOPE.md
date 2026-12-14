<!-- doc-class: normative -->
# 回归覆盖补强 — 回应 PM 指出的"10 个测试不够"缺口

PM 独立核验六问全过后指出：完整 DejaGnu 没跑出汇总数字，10 个 inherited 测试只覆盖补丁影响面一部分，更大范围回归未覆盖。本文补强。

## 零、DejaGnu 缺口已闭合（2026-12-15 补跑；正确语法找到）

之前卡在 `RUNTESTFLAGS` 语法试错（`cpp23.exp` / `g++.exp=...` 都不执行测试）。**正确的语法是 `dg.exp=<pattern>`**：

```
cd /mnt/sda1/gccdev/gccs-build/15.3.0/gcc
make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"      # 整个 g++.dg/cpp23/ 目录
make check-c++ RUNTESTFLAGS="dg.exp=class-deduction*"   # 只跑 class-deduction* 家族
```

实测（2026-12-15，build 树 cc1plus mtime Dec 14 18:13 = Richard Qin 补丁版）：

| 命令 | PASS | XFAIL | UNSUPPORTED | FAIL | XPASS |
|---|---|---|---|---|---|
| `dg.exp=cpp23/*` | 4766 | 113 | 16 | **0** | **0** |
| `dg.exp=class-deduction*` | 882 | 4 | 2 | **0** | **0** |

- 覆盖 `g++.dg/cpp23/` 全部 **245 个官方测试源**（4613+ 个断言级 PASS/FAIL 行）。
- **DejaGnu 实际调的 cc1plus 确认为补丁版**：日志里命令形如
  `.../gcc/testsuite/g++/../../xg++ -B.../gcc/testsuite/g++/../../ <test>.C`
  (`-B` 指向 build 树的 `cc1plus`，mtime Dec 14 18:13)；用同一形式对报者例子
  `reporter-vqKhr13Mx-ICEs.cpp` 得 rc=0（未修 install 树 g++ 是 rc=1 ICE），证明确为修好的二进制。
- 摘要证据：`dejagnu-cpp23-patched-summary.txt`（含 FAIL=0/XPASS=0 计数 + class-deduction-inherited* 逐条 PASS）。

**边界仍诚实**：这只覆盖了 `g++.dg/cpp23/` 一个目录，不是全量 g++ DejaGnu（那是上万测试）。但比之前的 10 个测试大得多，且 0 FAIL。

---

## 一、DejaGnu 为何不出数字（诊断，非补丁问题）

`make check-c++ RUNTESTFLAGS=cpp23.exp` 的 g++.sum 无 PASS/FAIL 行，g++.log 显示 0 个 .C 被执行。**根因未最终定位**：我试过多种 `RUNTESTFLAGS` 语法（`cpp23.exp`、`g++.exp=g++.dg/cpp23/...`、完整文件路径）都没让测试真正执行，log 停在 tool init 阶段。

**更正我先前的一个错误诊断**：我曾写"g++.dg 下 .exp 缺失、源码解包不完整"——**这是错的**。实测源码树 `/mnt/sda1/gccdev/gccs/gcc-15.3.0` 完整（145054 文件、`configure`/`libstdc++-v3` 齐全），`g++.dg/dg.exp`、`g++/g++.exp` 都在，`g++.dg` 下 33 个 `.exp` 齐全（analyzer/asan/dg/guality/lto/... ），18031 个 `.C` 测试也在。我最初的 `find .../testsuite/g++ -name '*.exp'` 零命中是路径写法（目录名带 `+`）的查询错误，被我误当成源码缺失。**编译器源码从头到尾完整，两个 cc1plus 都是从这份源码真编译出来的**——这不影响补丁的有效性，只说明我的 DejaGnu 调用姿势不对，待接手者用正确语法或新 build 补跑。

中途为让 DejaGnu 用修好编译器，曾临时把 install 树 cc1plus 覆盖为修好版（备份 `.pre-129335.bak`），诊断完成后已还原：install cc1plus sha256 `027ed774...` 与备份逐字一致、报者例子重新 rc=4 ICE；build 修好版 rc=0 不受影响。共享环境已恢复原状。

## 二、补强取证：cpp23 全目录 245 个官方测试，补丁前 vs 补丁后逐一对比

方法：源码树 `gcc/testsuite/g++.dg/cpp23/` 下全部 245 个 `.C`/`.cc` 测试，提取每个的 `dg-options -std=`（默认 c++23），用未修 cc1plus（install 树备份）与修好 cc1plus（build 树）逐一 `-fsyntax-only` 编译，对比 rc。

```
总计 = 245   不同 = 0
```

**245/245 行为完全一致**（`cpp23-245-tests-compare.tsv` 逐行可查，SAME 列全 YES）。

**方法有效性自检**（证明"差异=0"是有意义的绿、不是两版相同）：同一对 cc1plus 对报者例子 vqKhr13Mx 给出 rc=4（未修 ICE）vs rc=0（修好），能测出真差异；对 245 个官方测试差异为 0。

## 三、结论与边界

- 补丁在 cpp23 全目录 245 个官方测试上无行为变化——这是比原 10 个测试大得多的覆盖，回应了 PM 的关切。
- **边界仍诚实存在**：§零 已用正确语法跑通 DejaGnu 的 `g++.dg/cpp23/` 全目录（4766 PASS / 0 FAIL）与 `class-deduction*`（882 PASS / 0 FAIL）；仍非完整 g++ DejaGnu 全套（那是上万测试 + 运行语义检查）。若需更硬证据，可在正确配置的环境或上游 CI 补跑全量。

## 四、可复制命令

见 `verify-129335.sh`；245 对比的核心循环：
```
for f in $SRC/cpp23/*.C $SRC/cpp23/*.cc; do
  $UNFIXED -std=$std -quiet $INC -fsyntax-only "$f"; ru=$?
  $FIXED   -std=$std -quiet $INC -fsyntax-only "$f"; rf=$?
done   # 统计 ru != rf 的数量，应为 0
```
