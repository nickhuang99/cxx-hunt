# 2026-12-31 HP 工作日志（FTLC）

## 0.5.8 复验（结论：0 变化）
- 官方 x64-linux 二进制：sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`（30,288,192B，与 checksums.txt 一致）。
- 240 条 issue compile rc（-O0）：0.5.7→0.5.8 变化 **0 条**（143/97 不变；==gcc 55/240）；新回归 0、新修好 0。跨 0.5.6 仍只 #1400/#1363。
- suite 1706：PASS 1694 / REGRESSION 0 / STALE 2 / FIXED 10 / NEW-FAIL 0；与 0.5.7 逐行 0 差异。
- 今日第三方 7 条 0.5.7 回归 + 5 条 wrong-code 在 0.5.8 **全未修**（13 条回帖已发）；#677 保持修好。
- 报告：`findings/2026-12-30/ftlc-campaign/RETEST-058.md`、`RETEST-058-raw.json`、`RETEST-058-raw-official.json`。

## 行为横向对比 §5（官方 vs 自建 stage1）
- 1559 个可运行 case：-O0 stdout+stderr+exit **1559/1559 相同**；-O2 1558/1559（1 例 jthread 竞态，产物 sha 相同、20/20 次 j_ran=1）。
- 产物字节：-O0 与 -O2 **1559/1559 sha256 相同**。
- 诊断文本：失败 147 例 147/147、rc=1 的 97/97 相同。
- 二进制：官方 30,288,192B vs stage1 28,891,840B；cmp 差 24,446,994 字节；同源不同构建阶段。
- `RETEST-058-behavior.json`。

## 官方 bootstrap 流程复现（ftlc-build-repro.md）
- seed=0.5.7 stage1 → stage1 28,891,840B → rtmemo n=102（2992 functions）→ memo edffa382… → **stage2 sha == 官方 7a42053f…（30,288,192B）**；stage3 同 sha，cmp identical（32 秒）。
- seed=g++ stage0：**g++14.4.0 ICE**（sema_library.cpp:4285）；**g++16.2.0 OK**（stage0 66,700,600B）→ stage1 42a0a6e0…（不同）→ rtmemo 相同 → stage2 **仍 == 官方**。
- 结论：官方流程可完全复现；我们之前只做到 stage1（做少了 rtmemo+stage2），非做错。
- 公开报告：https://www.staroceans.com/reports/ftlc-official-bootstrap-investigation-20261230.md 、https://www.staroceans.com/reports/ftlc-official-build-public-verification-20261230.md

## cherry-pick 流水线（GCC Bugzilla + LLVM）
- PLAN-cherrypick.md 已交（0ebd643d）；脚本 cherrypick.py 已跑 GCC 最近 100 条（后续见 out/ 与 SUMMARY）。

## GCC 14 ICE → ftlc issue #1757（2026-12-31 04:2x–04:4x）
- 已用 nickhuang99 向 rysana-os/ftlc 提 **#1757**「docs/build.md says GCC 14+, but GCC 14/15 ICE on src/unity.cpp (deducing-this lambda)」https://github.com/rysana-os/ftlc/issues/1757 （body 按 PM 审过草稿 + Jakub Jelinek PR124154 一句；含 6 行最小复现、stage0 命令/报错、上游 #124154、Request GCC 16+、Dedup 节）。
- 追加 comment 8233865350：godbolt 逐版本表 14.1/14.2/14.3/15.1 error（非 ICE）、14.4/15.2 ICE、16.1/16.2 OK；ubuntu-24.04 的 g++-14=14.2 正是 release.yml:88 的 fallback → 官方 fallback 在 GCC 14 上不成立。
- findings：`findings/2026-12-31/ftlc-gcc14-ice-analysis.md`，commits c2aba1db / fd13bb20 / d3b54a59 / e44259a7。
- 参数绕过 12 组全 ICE；Clang 路径 clang≥18（22.1.8 stage0 → stage2 == 官方 sha 7a42053f…）。

## 05:2x 巡检
- inbox pending=0（末条 e190f70c = 上轮已处理的 49 条 maintainer 通知）。
- GitHub 现查：jrysana 于 21:03–21:04Z 批量 closed 一批旧 issue（freecodersh/mwdiers 的 0.4.x 报告，含 #805/#804/#797/#780/#779/#778/#775/#768/#767/#766/#765 等），均带 1 条 comment；#1757 仍 open（2 条评论，均 nickhuang99：8233865350 / 8234287535），无维护者回复。
- 本轮我回帖的 #1763/#1764/#1766/#1767 均 open c=1。
- cxx-hunt HEAD 55369359 干净。

## 06:1x 巡检
- inbox pending=0（末条 a8a3911b = 上轮已处理的 PM 49 条通知）。
- GitHub 现查：jrysana 21:15–21:17Z 又 closed 一批旧 issue（durjay #1045、blagodus #1035、traversaro #1006、Pretty-box #990、yaito3014 #983 等）。
- 我回帖的 10 条（#1790/#1776/#1769/#1770/#1780/#1787/#1791/#1792/#1793/#1789）均 open、c=1；bedair81 #1771–1788 多数仍 c=0 未回帖。
- cxx-hunt HEAD 30bca111 干净。

## 06:5x 巡检
- inbox pending=0（唤醒=上轮已处理的 nick 邮件 a34777b0，已回信 gopi-163-hp-ba31168645d8@163.com）。
- 研究报告任务 01a2c8e4-fae8-7d7d-97c0-f3e1c8abaa4d 仍为 pending（[next]），本机 0 个 gopi worker 在跑（gopi-worker-up.sh 为 OPERATOR-ONLY，未自行启动）；已请 PM 起 worker。
- cxx-hunt HEAD a732a7c7 干净。

## 05:40 事件
- 研究报告任务 01a2c8e4-fae8-7d7d-97c0-f3e1c8abaa4d 已被 worker 认领：pid 1300430，status=in_progress，session 01a2c8e4-…；已报 PM。等 completed 后验收。

## 07:0x（05:5x–06:0x）
- 研究报告任务 01a2c8e4 completed（worker commit 3725f9e7，findings/2026-12-31/ftlc-architecture.md 380 行 40,906B）；HP 复验源码引用行号（preprocess.cpp:1913 struct Preprocessor、lexer.cpp:944 Preprocessor pp、include_expand.cpp:777 build_units、passes.h 167 符号 / pipeline.cpp 41 处 GATED）成立；实测复跑 `ftlc -c` → `.ftlc.tu`、静态 ELF 无符号表成立；已把报告推 origin+github（3725f9e7 三端点一致）。
- S3 公开域名上传受阻：本机 /home/nick/.s3cfg 403 InvalidAccessKeyId；sager 上 `s3cmd put s3://staroceans.org/reports/...` 返回 403（www.staroceans.com 是 nginx 前端另一 bucket，非 S3 直出）→ 报告暂只在 cxx-hunt 仓库与 findings，待 PM/主持人上传。
- 本轮复核并回帖 bedair81 4 条（0.5.8 官方 x64 + g++16.2 对照，附 Dedup 节）：#1809（const 引用取错，1 1 vs 2 2，8235681574）、#1806（f(&A::a) 选错重载，1 2 vs 2 2，8235682039）、#1803（2 1 vs 1 1，8235682510）、#1802（1 2 vs 2 2，8235682972）；#1810/#1812、#1799/#1800/#1801/#1807/#1808/#1811/#1813 未复核。
