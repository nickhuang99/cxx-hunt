<!-- doc-class: normative -->
# 12-24 笔记 01：cppreference 第 6 批 5 例提交成功（revid 192611–192615）+ 8 编译器实测

时间：2026-12-24 04:53–04:55 CST（UTC 2026-12-23T20:53–20:55Z），账号 Nickhuang99（autoconfirmed）。

## 一、提交 5 页（提交前 action=query 验 `{{example}}` 空占位；提交后逐条回读含 |code=/|output=）

| # | 页面 | 提交前状态 | revid | 时间 (UTC) | 页面 URL |
|---|---|---|---|---|---|
| 1 | cpp/chrono/time_point/common_type | `{{example}}` 空 | **192611** | 20:53:16Z | https://en.cppreference.com/w/cpp/chrono/time_point/common_type |
| 2 | cpp/atomic/atomic_ref/fetch_sub | `{{example}}` 空 | **192612** | 20:54:01Z | https://en.cppreference.com/w/cpp/atomic/atomic_ref/fetch_sub |
| 3 | cpp/chrono/time_point/operator_arith | `{{example}}` 空 | **192613** | 20:54:29Z | https://en.cppreference.com/w/cpp/chrono/time_point/operator_arith |
| 4 | cpp/chrono/time_point/operator_inc_dec | `{{example}}` 空 | **192614** | 20:54:55Z | https://en.cppreference.com/w/cpp/chrono/time_point/operator_inc_dec |
| 5 | cpp/atomic/atomic_notify_all | `{{example}}` 空 | **192615** | 20:55:22Z | https://en.cppreference.com/w/cpp/atomic/atomic_notify_all |

## 二、8 编译器实测（-std=c++20 -fsyntax-only，5 例 × 8 = 40 格）
`evidence/matrix.tsv`：**40/40 rc=0**（gcc11.4 / gcc14.4 / gcc15.3 / gcc16.2 / clang13.0.1 / clang17.0.6 / clang22.1.8 / clang23.1.7）。

## 三、运行验证（GCC 16.2.0，-std=c++20，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）
- common_type：`true`
- fetch_sub：`old: 10, new: 7` / `old: 7, new: -13`
- operator_arith：`after +=: 15` / `after -=: 12`
- operator_inc_dec：`after ++tp: 11` / `tp++ returned: 11` / `now: 12` / `after --tp: 11` / `tp-- returned: 11` / `now: 10`
- atomic_notify_all（-pthread）：`waiter saw: 42` / `main: done`

## 四、备注与坑
- 提交走 `w/index.php?action=edit` 取 `wpEditToken` 表单 → POST `index.php?action=submit`（本站 API action=edit 返回 HTML help 页，不可用）。
- 本轮新坑：先前用 curl Cookie 头 + urllib 提交报「loss of session data」（session cookie 没随请求带上）；改用 `http.cookiejar.MozillaCookieJar` 加载 `cppref_owner.cookies` 经 HTTPCookieProcessor 发请求后成功。
- Not Done：网页端提交后截图 0 张（Cloudflare 拦无头浏览器，历批同）。
