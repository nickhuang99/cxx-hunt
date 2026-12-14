<!-- doc-class: normative -->
# 回归覆盖补强 — 回应 PM 指出的"10 个测试不够"缺口

PM 独立核验六问全过后指出：完整 DejaGnu 没跑出汇总数字，10 个 inherited 测试只覆盖补丁影响面一部分，更大范围回归未覆盖。本文补强。

## 一、DejaGnu 为何不出数字（诊断，非补丁问题）

`make check-c++ RUNTESTFLAGS=cpp23.exp` 的 g++.sum 无 PASS/FAIL 行，g++.log 显示 0 个 .C 被执行。根因：源码树 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/testsuite/g++.dg/` 下**测试驱动 .exp 文件缺失**（`find g++ -name '*.exp'` 零命中，只有 lib/g++.exp 是 tool init 非测试驱动），DejaGnu 无法发现测试。这是源码树解包不完整，与补丁无关。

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
- **边界仍诚实存在**：这不是完整 DejaGnu 全套（那是上万测试 + 运行语义检查），只是 cpp23 编译行为对比；完整 DejaGnu 因源码树 .exp 缺失在此 build 无法跑。若需更硬证据，应在源码完整的机器或上游 CI 补跑（与 PM 建议一致）。

## 四、可复制命令

见 `verify-129335.sh`；245 对比的核心循环：
```
for f in $SRC/cpp23/*.C $SRC/cpp23/*.cc; do
  $UNFIXED -std=$std -quiet $INC -fsyntax-only "$f"; ru=$?
  $FIXED   -std=$std -quiet $INC -fsyntax-only "$f"; rf=$?
done   # 统计 ru != rf 的数量，应为 0
```
