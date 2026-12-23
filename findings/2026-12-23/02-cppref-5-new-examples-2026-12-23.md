<!-- doc-class: normative -->
# 12-23 笔记 02：cppreference 第 5 批 5 例提交成功（revid 192465–192469）+ 8 编译器实测

时间：2026-12-23 09:15–09:17 CST（UTC 2026-12-23T01:15–01:17Z），账号 Nickhuang99（autoconfirmed）。

## 一、提交 5 页（提交前均 action=query 验 `{{example}}` 空占位；提交后逐条回读）

| # | 页面 | 提交前状态 | revid | 时间 (UTC) | 页面 URL |
|---|---|---|---|---|---|
| 1 | cpp/atomic/atomic_ref/fetch_add | `{{example}}` 空 | **192465** | 01:15:33Z | https://en.cppreference.com/w/cpp/atomic/atomic_ref/fetch_add |
| 2 | cpp/atomic/atomic_ref/fetch_and | `{{example}}` 空 | **192466** | 01:15:55Z | https://en.cppreference.com/w/cpp/atomic/atomic_ref/fetch_and |
| 3 | cpp/atomic/atomic_flag/test | `{{example}}` 空 | **192467** | 01:16:16Z | https://en.cppreference.com/w/cpp/atomic/atomic_flag/test |
| 4 | cpp/atomic/atomic_ref/compare_exchange | `{{example}}` 空 | **192468** | 01:16:37Z | https://en.cppreference.com/w/cpp/atomic/atomic_ref/compare_exchange |
| 5 | cpp/atomic/atomic_ref/is_lock_free | `{{example}}` 空 | **192469** | 01:16:57Z | https://en.cppreference.com/w/cpp/atomic/atomic_ref/is_lock_free |

回读：`action=query&revids=192465..192469&rvprop=content` 5/5 含 `|code=` 与 `|output=` 且非空（`evidence/revids-2026-12-23.json`）。

## 二、8 编译器实测（-std=c++20 -fsyntax-only，5 例 × 8 = 40 格）

`evidence/cppref5-matrix8-2026-12-23.tsv`：**40/40 rc=0**（gcc11.4 / gcc14.4 / gcc15.3 / gcc16.2 / clang13.0.1 / clang17.0.6 / clang22.1.8 / clang23.1.7）。

## 三、运行验证（GCC 16.2.0，-std=c++20 -pthread，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）

- fetch_add：`value: 2000` / `fetch_add returned: 1995` / `value: 2005`
- fetch_and：`old: 10, new: 2`（0b1010 & 0b0110 = 0b0010）
- test_flag：`initial test(): 0` / `test_and_set() returned: 0` / `after set, test(): 1` / `after clear, test(): 0`
- compare_exchange：`first:  ok=1 expected=10 value=20` / `second: ok=0 expected=20 value=20`
- is_lock_free：`is_lock_free: true` / `is_always_lock_free: true`

## 四、备注
- 前几批（12-18 stack；12-19 7 例 192211–192240；12-20 10 例 192250–192259；12-21 6 例 192292–192310）已提交在册；本批为第 5 批 5 页。
- 候选页来源：本地 cpp-20250209 镜像 grep 'no example' 954 页 → action=parse 回读页面 HTML 确认 'Reason: no example' → action=query wikitext 确认 live 仍为 `{{example}}` 空占位（避免踩「整页转写 / include page 重定向页」坑）。
- 提交方式：w/index.php?action=edit 取 wpEditToken 表单（含 wpUnicodeCheck）→ POST action=submit；API action=edit 对本站返回 MediaWiki API help 页（非 JSON），不可用。
- Not Done（诚实）：网页端提交后截图 0 张（Cloudflare 拦无头浏览器，前批同）。
