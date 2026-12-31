# FTLC 0.5.11 复测（RETEST-0511，HP，2027-01-01 07:5x CST / 2026-12-31 23:5xZ）

## 0.5.11 从哪来（实测）
- releases API：tag `0.5.11`，published_at `2026-12-31T23:00:13Z`，release body 只有 3 条（FTL TS 0.25.3、`int* p(decltype(box)::ptr);` 被当函数声明、various fixes）。
- 官方 x64-linux 二进制：`ftlc-x64-linux` 30,559,360B，sha256 `f9569cc8266d36ea9a93e001c189b75e3ce82b9ef6949c1974f90578c3a0d73a`（= 官方 checksums.txt），存 `/mnt/sda2/clangdev/ftlc-0.5.11/official/ftlc-x64-linux`，`--version` = `ftlc 0.5.11 (x64-linux)`。
- 下载通道：GitHub release asset 直链走 IPv6 不通、走 IPv4 慢，用 **24 路 Range 并行 + 断点续传**（API asset 端点取签名 URL）拿完，sha256 过官方校验。checksums.txt 存同目录。
- 平台范围：**只测 x64-linux**；a64-linux / a64-macos / x64-windows / wasm 未测，不外推。

## 头部结论（240 条 issue 全集，compile rc，-O0）
- 240 条：**0.5.10 → 0.5.11 变化 0 条**（逐条 compile rc 完全相同：rc=0 143 / rc=1 97；== gcc 仍 55/240）。
- **新回归 0 条、新修好 0 条**（就 240 条 compile-rc 口径）。
- 诊断文本：97 条 rc=1 中 93 条首行错误文本逐字相同（仅测试临时路径 `/tmp/rt060/` → `/tmp/rt0511/r/` 不同），4 条（#1639 #1594 #1561 #1399）仅因 200 字符截断边界不同（前缀完全相同，非诊断变化）。
- 原始 JSON：`findings/2026-12-30/ftlc-campaign/RETEST-0511-raw-official.json`（脚本 `tools/retest0511.py`）。
- 与 0.5.11 自建 stage1（`/home/nick/work/ftlc-upstream/build/stage1`，`7dbc80b`）的 suite 逐行一致（cols 1-8 全同，仅 build 列 stage1/binary 不同）。

## suite 1706 例（run-suite.sh --jobs 8，官方 0.5.11 二进制）
- `cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0 seconds=24`
- TSV：`findings/2026-12-30/ftlc-campaign/suite/baseline/run-0.5.11-official.tsv`。
- 与 `run-0.5.10-official.tsv` 排序后逐行 diff **0 差异**（1707 行全同）；与 timer 前次跑出的 `run-0.5.11-7dbc80b.tsv` cols 1-8 全同。

## 0.5.11 源码改动（`git diff 7233e2e..7dbc80b -- src/`，1 个 commit `7dbc80b`）
- `src/front/lexer.cpp`（+16）：`splice_before()` 提取（行拼接 \\ 判定），chunk_starts 里遇行拼接行跳过。
- `src/front/parse_decls.cpp`（+53/-…）：`first_arg_is_member_value` → `an_arg_is_member_value`，新增 `decltype(...)::` 参数成员值识别（修 `int* p(decltype(box)::ptr);` 被读成函数声明）。
- `src/rt/prelude/type_traits.hpp`（+22）：`std::quoted` 改模板化（`__ftl_quoted_in<S>`），char 版接受 `const C*` / `basic_string<C,Tr,A>` 且 `requires(is_same_v<C,char>)`；加 char 流上的 `operator<<`/`operator>>` for `__ftl_quoted_in<S>`。
- `src/rt/prelude/wide_streams.hpp`（+12）：wide `quoted` 约束由 `__ftl_generic_stream<C,Tr>` 改为 `!is_same_v<C,char>`，补 char `__ftl_quoted_in<S>` 的宽流重载。
- `src/version.h`：0.5.10 → 0.5.11。
- `ts/` 171 文件大改（FTL TS 0.25.3：vfs_match 等），不在本复测范围。

## 0.5.11 release-notes 两条对应实测
- `int* p(decltype(box)::ptr);`（`struct S{using ptr=int*;}; S box; int* p(decltype(box)::ptr);`）：0.5.10 rc=0、0.5.11 rc=0、gcc 16.2.0 rc=0 —— 这个最小形式 0.5.10 就已经接受（0.5.10 的 `decltype(box)::ptr` 走的是 `decltype(expr)::name` 路径，见 RETEST-060）；0.5.11 改的是「作为函数参数列表的第一个参数」的歧义识别（`an_arg_is_member_value`）。
- `std::quoted` 模板化：0.5.10/0.5.11 对 `std::string`、`std::wstring` 的 `std::quoted` 输出均 rc=0 且运行结果一致。

## 240 条 corpus 现状（API 实测）
- `author:nickhuang99 state:open` = 222 条（全仓）；240 条 corpus 内 **158 open / 82 closed**。
- 今日（UTC 2026-12-31）我方新提 9 条（#2413–#2421）：9/9 open、0 comments；其中 0.5.10/0.5.11 上均未修（Q12/Q4/Q5/Q10 最小复现 0.5.11 逐条复跑 rc=1 一致）。

## 维护者通知（回合内只读一次，无脚本、无 timer）
- `GET /notifications?all=false`：17 条未读，其中 rysana-os/ftlc 1 条 — thread `28523647021`（fufulog 在 #1672 的新评论 8259505791，0.5.10 仍复现的第三方补充，无名指到我方）；已 PATCH 标记已读。ftlc 侧未读归 0。
- timer 状态：PM 已 `systemctl --user disable --now` 两个 timer（`ftlc-maintainer-poll.timer`、`ftlc-upstream-watch.timer`，`list-timers` 0 条 ftlc）；**HP 不再建任何 timer / 循环 / 常驻脚本**，维护者通知改回合内一次只读 GET。

## 下一步
- 等 PM 给 20:00 总账窗口；其间继续 bible-notes、cppref example、agent-surface、C++23 新面扫描（全部回合内一次性动作，无后台脚本）。
