# FTLC 0.6.2 复测（RETEST-062，HP，2027-01-02 08:0x CST）

## 0.6.2 从哪来（实测）
- releases API：tag `0.6.2`，published_at `2027-01-01T17:25:13Z`（同日 0.6.0 05:22:53Z、0.6.1 07:15:10Z）。
- 官方 x64-linux 二进制：`ftlc-x64-linux` 33,318,528B，sha256 `67616cd9ab90d3e6ac9d6ac946d29fc38cf2ae6886465ee05f58a2b10b506d68`（= checksums.txt 同值），存 `/mnt/sda2/clangdev/ftlc-0.6.2/ftlc-x64-linux`（`--version` → `ftlc 0.6.2 (x64-linux)`）。
- 平台范围：**只测 x64-linux**；a64-linux / a64-macos / x64-windows / wasm / cuda 未测，不外推。

## 结论（240 条 issue 全集，compile rc，-O0）
- **0.5.11 → 0.6.2 变化 0 条**：逐条 rc 完全相同（143 条 rc=0 / 97 条 rc=1）；gcc 16.2.0 对照也一致（150/90）。
- 诊断首行文本 120 字符：0 条不同（仅测试临时目录路径不同）。
- 原始 JSON：`findings/2026-12-30/ftlc-campaign/RETEST-062-raw-official.json`（与 0.5.11 同 shape：n/std/title/state/c9(0.5.11)/c10(0.6.2)/cg/e9）。

## suite 1706 例（run-suite.sh --jobs 8，官方 0.6.2 二进制）
- `cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0 seconds=11`
- TSV：`findings/2026-12-30/ftlc-campaign/suite/baseline/run-0.6.2-official.tsv`；与 `run-0.5.11-official.tsv` 排序后逐行 diff **0**。

## 今日 11 条新 issue 在 0.6.2 下
- 11/11 仍复现（与 0.5.11 rc 相同）：#2485 rc=0（仍接受 span<volatile int>）、#2486–#2491/#2493/#2503–#2505 全 rc=1 同报错。

## 0.6.0–0.6.2 release-notes（实测取回）
- 0.6.0（05:22Z）：FTL 库随编译器（<ftl/crypto.h> tls/web/compress/json/jit）、CUDA（ftlc-cuda）；sha256 用 SHA 指令；to_chars/format/print 最短 double 更快。
- 0.6.1（07:15Z）：修 0.6.0 regression #2444（`X b({a})` 选错构造函数）。
- 0.6.2（17:25Z）：14 个性能 case（#2424–#2440 若干）；ftl/web.h & tls.h 安全/内存限修（#2445–#2448）；various fixes。
- 240 条 corpus 口径下：0.6.x 系列没有修好任何一条 corpus issue（0 变化）。

## 命令（可复算）
- 240 条：`python3 /tmp/retest062.py /mnt/sda2/clangdev/ftlc-0.6.2/ftlc-x64-linux /tmp/rt062/raw.json`（脚本 = tools/retest0511.py 换对照文件为 RETEST-0511-raw-official.json、目录 /tmp/rt062/r）。
- suite：`cd findings/2026-12-30/ftlc-campaign/suite && bash run-suite.sh --ftlc /mnt/sda2/clangdev/ftlc-0.6.2/ftlc-x64-linux --out /tmp/rt062/run-0.6.2-official.tsv --jobs 8`
