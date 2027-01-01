# 解禁确认 + 旧 issue 改正 + 今日新 C++23 缺陷（2027-01-01 13:18Z）

触发：nick 2027-01-01 邮件（经 PM 转达）三点直令。

## ① 探解禁：已解禁（实测 HTTP 201）
- 时间：**2027-01-01T12:46:11Z** 第一条实质评论（对 #2413 `--std=c++23 -O0` 在 ftlc 0.5.11 上复测：仍 ICE signal 11）→ 201，comment id **8281303037**，URL https://github.com/rysana-os/ftlc/issues/2413#issuecomment-8281303037
- 2027-01-01T13:18:11Z / 13:18:15Z 新提 2 条 issue 均 201。
- 对比：block 期（2026-12-31T14:30Z 前后）POST /issues 与 POST /issues/*/comments 均 403 Blocked。
- 结论：**block 已解除，写入恢复**；比 2027-01-01T14:15:06Z 的 24h 名义到期提前到 12:46Z 前（实测首写成功时刻）。

## ② 旧 issue 改正（共 92 条：关 6 + 改题 86）
### 关闭 6 条（与 FTLC C++23 目标不一致的）
逐条：先发 close comment（说明为什么越界 / by design），再 PATCH state=closed, state_reason=not_planned。
| # | 原因 | URL |
|---|---|---|
| 1319 | `A<{3}>` braced NTTP 是 C++26 (P2308R1)，C++23 下拒绝是合规 | https://github.com/rysana-os/ftlc/issues/1319 |
| 1322 | comma friend-class list 是 C++26 (P2893R3) | https://github.com/rysana-os/ftlc/issues/1322 |
| 1324 | structured binding as if-condition 是 C++26 (P0963R3) | https://github.com/rysana-os/ftlc/issues/1324 |
| 1351 | span CTAD from integral_constant 是 C++26 (P3029R1) | https://github.com/rysana-os/ftlc/issues/1351 |
| 1355 | expected equality constrained (P3379R0) 是 C++26 | https://github.com/rysana-os/ftlc/issues/1355 |
| 1582 | version gate：docs/differences.md 明示低于 c++26 一律按 C++23 编译 → by design | https://github.com/rysana-os/ftlc/issues/1582 |

### 改题 86 条（去掉误导性的「C++20:/C++17:/C++14:/C++11:/C++26:/C++20/23:」前缀 → 「C++:」）
理由：这些 issue 在 `-std=c++23 -O0` 下仍复现（cleanup-recheck A 组），前缀暗示「只在旧 std 下成立」，与 FTLC 只实现 C++23 的定位冲突；统一改为 `C++:`。
逐条 log：`retitle.log`（86 行，每行 number / HTTP / ok / 旧题 / 新题）。
其中 1214 / 1217 / 1218 另去掉了标题里的「under -std=c++17」（实测 C++23 下同样复现）。
- 86/86 HTTP 200 且回读 title == 新题；0 失败。
- 例外：1579 未改（GNU g++20 flag 名，非 C++23 问题，见 log 外的 final.tsv；其首 flag gnu++ 未在 86 内）。
- 结果：author:nickhuang99 state=open 现 **211 条**（原 217），标题以 C++20/26 等旧 std 开头的残留 **0 条**。

## ③ 今日（2027-01-01 UTC）新发现的 C++23 真缺陷
来源：support-matrix（0.5.9）未通过项逐条排查 + 0.5.11 三方实测核对（ftlc 0.5.11 x64-linux vs gcc 16.2.0 vs clang 22.1.8 + libstdc++ 16 头）。
**新提 2 条**（均 HTTP 201，2027-01-01T13:18Z，author=nickhuang99，state=open）：
| # | 标题 | 三方 | godbolt |
|---|---|---|---|
| 2458 | C++23: `std::ranges::contiguous_range<std::vector<bool>>` is true | ftlc 1 vs gcc/clang 0 | https://godbolt.org/z/bPc47d4nh |
| 2459 | C++23: spanstream/ispanstream/ospanstream `rdbuf()` is not noexcept | ftlc rc=1 vs gcc/clang rc=0 | https://godbolt.org/z/dhnYjK1qW |
草稿全文：`issue-2458.md` / `issue-2459.md`。

其余矩阵未通过项经查重后**归并已有 open issue，不重复提**：
- contiguous 族：#1424（view_interface data/size/subscript ADL-only contiguous view）、#274（vector<bool>::reference is bool&）
- spanstream noexcept：#1469 (char_traits)、#1471 (bitset) 不同类；#825/#826 closed
- ranges/chunk/adjacent/slide 迭代器：#1522 #1595 #1594 #1599 #1368 #1521 #1640 #1639 #1593
- container from_range 构造：#1633；stack 构造：#1632；values_view：#1520
- format：#1636 #1381 #1382 #1383(closed)；forward in unevaluated：#1387 (open)
- stacktrace hash：**#1386 open**（本机实测 ftlc 0.5.11 rc=1 复现）
- view_interface cbegin/cend：**#1398 open**（本机实测 ftlc 0.5.11 rc=1）

### 今日总数（API 实测）
`repo:rysana-os/ftlc author:nickhuang99 created:2027-01-01T00:00:00Z..` → **2 条**（#2458 #2459）；加上 2026-12-31T23:47–23:50Z 的 #2413–#2421 共 11 条（CST 口径今日凌晨）。
