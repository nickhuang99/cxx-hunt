# FTLC 0.5.10 复测（RETEST-060，HP，2026-12-31 21:3x CST）

## 0.5.10 从哪来（实测）
- releases API：tag `0.5.10`，published_at `2026-12-31T12:38:08Z`，16 assets（含 ftl-ts-* 与 ftlc-0.5.10-src.tar.gz 5,180,006B）。
- 官方 x64-linux 二进制：`ftlc-x64-linux` 30,555,328B，sha256 `855dd1b0cedc05b9b3780219dd28a95a7ead1ddfec97196647e11a4c7832ebc0`（与 checksums.txt 一致），存 `/mnt/sda2/clangdev/ftlc-0.5.10/official/ftlc-x64-linux`，`--version` = `ftlc 0.5.10 (x64-linux)`。
- 源 tar：`ftlc-0.5.10-src.tar.gz` 5,180,006B，sha256 `e281a8ce6be3f282474c2cb309eddbc9dc972ac87c53f31184123847f52a3154`（= checksums.txt）。
- **下载通道实测（如实记录）**：`github.com/.../releases/download/0.5.10/` 走 IPv6 000 超时、走 IPv4 200 但单流 ~40KB/s（30s 442KB）；API asset 端点 Range 分块同样慢。搜到的 searchbot 镜像 scp 也慢。最终用 **curl -4 24 路 Range 并行 + 断点续传**（`/tmp/d19/dlresume.py`）把二进制与 src tar 下完；两文件 sha256 均通过官方 checksums.txt 校验。

## 头部结论（compile rc，-O0，240 条 issue 全集）
- 240 条 issue：**0.5.9 → 0.5.10 变化 0 条**（逐条 compile rc 完全相同：rc=0 143 / rc=1 97，与 0.5.9 相同；== gcc 仍 55/240）。
- **0.5.9→0.5.10 新回归 0 条、新修好 0 条**（就 240 条 compile-rc 口径）。
- 原始 JSON：`findings/2026-12-30/ftlc-campaign/RETEST-060-raw-official.json`（脚本 `tools/retest060.py`，字段 n/std/title/c9/c10/cg/e9）。
- 平台范围：只测 **x64-linux**；a64-linux/a64-macos/x64-windows/wasm 未测，不外推（0.5.10 的 release notes 主打 arm64 改进，见 §release notes）。

## suite 1706 例（run-suite.sh --jobs 8）
- 0.5.10 官方：`cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0`（14s）。
- TSV：`suite/baseline/run-0.5.10-official.tsv`；与 `run-0.5.9-official.tsv` 排序后逐行 diff **0 差异**（1707 行全同）。

## §4 `--from-source` 自举：stage2 sha == 官方
- 用官方 0.5.10 二进制当 stage0，手动执行 docs/build.md 全流程（mkembed → mkimage → stage1 → rtmemo 44 次 → mkembed --rtmemo → stage2 → stage3）：
  - stage1 sha256 `a9c159ae50e83992963576b61614d1ff7f4107b8fc55fff44f5cf03d7f7b04e9`
  - rtmemo 2992 functions（1591 codes，1,324,475 bytes）
  - stage2 sha256 **`855dd1b0cedc05b9b3780219dd28a95a7ead1ddfec97196647e11a4c7832ebc0`** = 官方 checksum 逐字节一致
  - stage3 sha256 同；`cmp stage2 stage3` → same；`cmp stage2 official` → same
- 结论：0.5.10 的自举到同字节在本机手动路径下成立。

## 第三方未修 issue 复测（0.5.10 x64-linux，逐条回帖）
- **0.5.7 回归 7 条（tomholz/rosenk，两文件用例）**：重拆分文件复跑，0.5.9 与 0.5.10 仍 rc=1（错误文本一致）→ 全部回帖「still reproduces on 0.5.10」：
  - #1670 → 8255589532 · #1671 → 8255590252 · #1672 → 8255590780 · #1673 → 8255593492 · #1674 → 8255594185 · #1675 → 8255594614 · #1676 → 8255595398
- **wrong-code 5 条（blagodus/sadie-f2）**：0.5.10 -O0 与 -O2 实测仍错 → 回帖：
  - #1678 打印 `2`（应 2.5）→ 8255595933 · #1679 打印 `5 / 4`（应 5 / 5）→ 8255596379 · #1680 -O2 `0 0 0`（应 3 6 9）→ 8255597593 · #1681 打印 `abcdef`（应 def）→ 8255598252
  - #1677：x64-linux 0.5.9/0.5.10 的 -O0/-O2 均只打印 `7 0`（无 never-constructed 析构行）→ 回帖说明 x64 没有复现，与报告自述「seen with macOS arm64 binaries」一致 → 8255599121
- 汇总：12 条第三方未修 issue 回帖（11 条确认未修 + #1677 记 x64 不复现）。正文 ≤40 行、版本锚定 0.5.10 sha 855dd1b0…2ebc0。

## 0.5.10 已修项（release notes + 维护者回帖核对）
- release notes（thread 28541749115 / GitHub release body）要点：arm64 指令数约 -5%、循环/调用密集最多 -1/3（寄存器跨调用保留、PC 相对访问全局、栈上参数的尾调用、strlen/strchr/memchr/strcmp 16 字节向量、更多循环向量化 #894/#1183）；所有目标寄存器分配与指令选择改善（#546/#1162）；优化下「load 越过永不返回的调用」错代码修复；编译缓存符号链接/选项值/硬链接失效与 `FTLC_CACHE_VERIFY=full`（#522）；arm64 fmaxf/fminf ±0；macOS 线程变量析构；AVX2 无符号比较 `(unsigned)x > UINT_MAX ? x : 0` 错代码；`ftlc upgrade --from-source` 非 x86-64 Linux 停止。
- 维护者 jrysana 明确标 **Fixed in 0.5.10** 并已 closed 的 3 条（+2）：
  - #1183（a64 smulh）closed 12:57:28Z · #1162（循环值上栈）closed 12:57:01Z · #546（过滤 reduction 向量化）closed 12:56:44Z · #522（embed 缓存）closed 12:56:24Z；#894（a64 三 float 记录循环）仍 open，但 jrysana 13:06 评论说四个循环已向量化，仅剩 4x4 矩阵 double 点一条。
  - 这些是 arm64 / 性能类：**x64-linux 上只能按源码/功能面确认，不作为我可复现的数值**；#369（0.5.7 已修，constinit）仍 closed，rosenk 在 0.5.10 上提的 follow-up（char 数组存自身地址）是另一例，未在本轮验证。

## 待办 / 下一轮
- 0.5.10 的 3 条 Fixed 属 a64 性能，不阻塞；240 条 core 与 suite 都无变化。
- 今日新开 issue（#2369–#2373）均 open，未在 0.5.10 修复。
