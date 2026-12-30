# FTLC 0.5.7 复测（HP，2026-12-30 23:5x）

## 0.5.7 从哪来（实测）
- releases API：tag 0.5.7 published 2026-12-30T15:24:23Z，assets 8 个；官方 checksums.txt：`ftlc-x64-linux` sha256 `b8077dbda8b938508c9f225ef264512b1f9ce184f72baf5b6abd67557f0de793`。
- 官方 x64-linux 二进制下载在 HP 网络被限速（~1.3MB/s→~6MB/min，14 分钟只到 3MB，job 已停，未校验官方二进制）；改用 `/home/nick/work/ftlc-upstream` 的 tag `b4d0130`（0.5.7 源码，docs/changes.md 首节 0.5.7）按 docs/build.md 已生成的 `build/stage1`：`ftlc 0.5.7 (x64-linux)` 28,745,344B，拷贝到 `/mnt/sda2/clangdev/ftlc-0.5.7/ftlc-0.5.7-stage1`。**官方二进制 sha 校验未做**（网络阻塞，如实记）。
- 2026-12-30 23:30 CST tag b4d0130 已在盘上，`upstream-head.txt` 追加 b4d0130。

## ① 三版本 matrix（我们 240 条 issue，API author:nickhuang99 全量 240 条 #1180–#1640，每条第 1 个代码块，按 body 里 -std=c++NN，缺省 c++20）
- 0.5.5 / 0.5.6 / 0.5.7（+ gcc 16.2.0）各编一次，compile rc 记录在 `RETEST-057-raw.json`。
- 与 0.5.6 比：**变化仅 2 条**：
  - **#1400 修好**（C++23 container adaptor formatter：0.5.6 rc=1 `incomplete type std::tuple_size<std::queue<…>>` → 0.5.7 rc=0，gcc=0）。
  - **#1363 变严（非回归，是 0.5.7 跟标准）**：C++23 `std::range_formatter` 接受非 formattable 的 T；0.5.5/0.5.6 rc=0，0.5.7 rc=1（`call to deleted default constructor of std::range_formatter`）——gcc 也是 rc=1，所以是从「错接受」修成「正确拒绝」。
  - 其余 238 条 0.5.6→0.5.7 编译行为不变。（240 条 = 0.5.7 rc=0 148 / rc=1 92；0.5.6 rc=0 150 / rc=1 90；0.5.5 rc=0 147 / rc=1 93。）
- 相对 0.5.5 的累计：0.5.5→0.5.7 修好 3 条（#1297、#1376、#1400），0.5.6 已修的 5 条（#1297/#1376/#1377/#1378/#1379）在 0.5.7 仍保持修好；0.5.5 错接受、0.5.6/0.5.7 已正确拒绝 5 条（#1332/#1377/#1378/#1379/#1363）。
- **0.5.7 新回归：0 条**（0.5.6 rc=0 → 0.5.7 rc≠0 的没有）。
- 说明：#1363 的 rc=0→1 不计回归（gcc=1，正确拒绝）；「0.5.7 compile rc == gcc」计数 55/240（0.5.6 53、0.5.5 47）。

## ② suite 1706 例
- `suite/run-suite.sh --ftlc …/ftlc-0.5.7-stage1 --jobs 8`：**cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0，15s**。
- 对比 0.5.6 基线：0.5.6 是 PASS 1697/REGRESSION 2（旧期望）/0.5.5 是 1704/0。0.5.7 新 FIXED 10 例：cpp11-batch-01/n2255-type-traits、cpp23-lib-batch-10/basic_string-assign_range、replace_with_range、assign_range、append_range、cpp23-lib-batch-12/17-forward、cpp23-lib-batch-13/08-queue-formatter、10-std-formatter-queue、cpp23-lib-batch-16/pq-formatter、cpp26-lib-batch-02/p2870r3-remove-reserve-noarg。
- 2 例 EXPECTATION-STALE（旧期望与 0.5.7 行为变化，非缺陷）：cpp14-lib-batch-01/02-transparent-operator-functors、cpp23-lib-batch-06/05-range-reference-traits。
- TSV 落 `suite/baseline/run-0.5.7-stage1.tsv`；raw JSON `RETEST-057-raw.json`。

## ③ 三条修好的运行期复核（HP 四家）
- #1400：0.5.7 rc=0 输出 `int=[[1, 2]]`，gcc 16.2.0 带 gcc16 headers 同样 `int=[[1, 2]]`（早先用默认头 gcc 报缺 <format>，加 -isystem 16.2.0 后一致）。
- #1297：两者均编译 rc=0 无输出（deprecated reserve() 无参重载可编译）。
- #1376：两者均输出 `234`。
