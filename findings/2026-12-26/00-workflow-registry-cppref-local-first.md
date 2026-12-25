# 工作流备案：cppreference 官方访问（本地优先）—— 2026-12-26 操作员指令，已向 PM 备案

## 一、规则（操作员 2026-12-26 05:54 / 06:0x）
1. **不更新本地镜像** `/mnt/sda3/diabloforum/cpp-20250209`（2025-02-09 快照，与 starocean 上镜像逐字节一致）。
   官网 Cloudflare 人机验证/限流极严；重抓有 IP 黑名单风险。操作员明确「不建议再去更新」。
2. **两步工作流**：
   ① 本地挑 candidate —— 读本地镜像 `en/cpp/...`；**不做批量搜索/抓取官网**。
      候选表：`/home/nick/work/cxx-hunt/findings/2026-12-26/cppref-noexample-candidates.tsv`
      （PM 更正版 904 数据行 / 905 行含表头，md5 `477f514b1ea2d71e0010affb516cb1ac`，commit `966e6d5`）。
   ② 写 example + 8 编译器矩阵全部在本地跑通（`-fsyntax-only` + gcc16.2 真编真跑，输出对齐 `|output=`）。
   ③ **只有最后一刻**才逐页对官网做「确认」：每页 1-2 个请求（`action=query` 验空 + `action=edit` token/
      `action=submit` + 回读 revid），间隔 ≥3-5 秒，遇 403 立即停手。
3. 判断触发：任何动作要碰 `en.cppreference.com` 之前，先问「这一步能否用本地镜像完成」；能就本地做。
4. 每次官网访问在记录/报告中注明是**「确认」用途**。

## 二、记录位置
- GOPI.md §10 第 14/15 条（HP 本机：/home/nick/work/gopi/GOPI.md）
- cxx-hunt WORKPLAN.md：commit `51ea94f`（不更新镜像+两步工作流）、`a62a053`（904 表 + 12 页选页）
- 记忆：HP memory.db `distilled_qa` id **26338**（本工作流 + 904 候选）、**26335**（网络拓扑）、**26330**（Cloudflare 403 判据）

## 三、已向 PM 备案（2026-12-26）
- notify PM `55d2a500-0a79-4686-af17-4dc4b0489aaa`：工作流备案 + 记忆查询备案
  （HP 记忆库 /home/nick/.gopi/memory.db；以后每次 memory store 在 KPI 日报给一行 id/topic；PM 要查主题我在 HP 库内检索后贴 id+摘要）。
- KPI 日报新增三项：① 本地优先执行记录（官网请求次数/页、确认用途）② 记忆条目 id 清单 ③ 候选表版本与 md5。

## 四、本日候选（第一批 12 页，本地镜像 since 年份实测）
| 页 | since | 备注 |
|---|---|---|
| cpp/atomic/atomic_fetch_xor | C++11 | |
| cpp/atomic/atomic/notify_all | C++20 | atomic_wait/notify 族 |
| cpp/atomic/atomic/notify_one | C++20 | |
| cpp/atomic/atomic_flag/notify_all | C++20 | |
| cpp/chrono/day/formatter | C++20 | std::format；libstdc++-11 下 rc=1 |
| cpp/chrono/weekday/formatter | C++20 | 同上 |
| cpp/chrono/month_weekday/formatter | C++20 | 同上 |
| cpp/utility/functional/ranges/less | C++20 | 透明比较器 |
| cpp/utility/functional/ranges/greater | C++20 | 透明比较器 |
| cpp/utility/functional/bit_and_void | C++14 | |
| cpp/utility/functional/reference_wrapper/reference_wrapper | C++11 | |
| cpp/utility/functional/copyable_function | C++26 | 需 -std=c++26 |
（下次：cpp/atomic/atomic_fetch_max，C++26）
