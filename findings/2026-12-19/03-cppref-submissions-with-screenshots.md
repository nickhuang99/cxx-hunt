<!-- doc-class: normative -->
# 12-19 追加：cppreference 7 例提交状态 + 截屏 + 链接清单（操作员 12-19 指示）

## 一、7 例提交状态（实测，全部回读 action=query 验证）

| # | 页面 | 状态 | revid | 时间(UTC) | 页面 URL |
|---|---|---|---|---|---|
| 1 | cpp/types/is_swappable | ✅ 已提交 | **192211** | 2026-12-19T05:01:34Z | https://en.cppreference.com/w/cpp/types/is_swappable |
| 2 | cpp/string/basic_string/stof | ✅ 已提交 | **192212** | 2026-12-19T05:01:49Z | https://en.cppreference.com/w/cpp/string/basic_string/stof |
| 3 | cpp/thread/barrier/arrive_and_wait | ✅ 已提交 | **192213** | 2026-12-19T05:02:06Z | https://en.cppreference.com/w/cpp/thread/barrier/arrive_and_wait |
| 4 | cpp/thread/stop_source/request_stop | ✅ 已提交 | **192214** | 2026-12-19T05:02:29Z | https://en.cppreference.com/w/cpp/thread/stop_source/request_stop |
| 5 | cpp/utility/compare/strong_order | ✅ 已提交 | **192215** | 2026-12-19T05:02:43Z | https://en.cppreference.com/w/cpp/utility/compare/strong_order |
| 6 | cpp/utility/expected/bad_expected_access | ✅ 已提交 | **192216**→**192217** | 05:08:00Z/05:08:18Z | https://en.cppreference.com/w/cpp/utility/expected/bad_expected_access |
| 7 | cpp/utility/tuple/common_type | ✅ 已提交（12:30:30Z 冷却后成功） | **192240**（中间 192238/192239 为两次试探性提交，最终修订 192240 去掉 draft 注释与占位 output） | 2026-12-19T12:30:30Z | https://en.cppreference.com/w/cpp/utility/tuple/common_type |

- **7/7 全部提交完成**：前 6 例 05:01–05:08Z 一次成功；第 7 例（common_type）经历 Cloudflare 403 后于 12:30:30Z 成功（final revid **192240**）。回读用 `action=query&prop=revisions&rvprop=ids|timestamp|user|comment` 逐条验证（见 `artifacts/cppref-revids-2026-12-19.json`）。
- 第 6 例首版 output 行写错（192216），随即用实测输出 `error: file not found` 修正为 **192217**（同一分钟，自纠）。
- 第 7 例（common_type）05:0x 多次遇 `HTTP 403 Forbidden`（Cloudflare 挑战页）；排查发现 403 是内容/时间相关而非页面保护（protection=[]）；12:23Z 先做两次小试探提交 192238（加 probe 注释）/192239（填入代码但 output 暂写 X），12:30:30Z 最终修订 **192240** 去掉 draft 注释与占位 output、alt text 为实测输出。
- 账号：操作员 autoconfirmed 账号 Nickhuang99（groups ["*","user","autoconfirmed"]，editcount 39→46，rate limit 8 edits/60s）；MediaWiki API `action=edit` 需要**两次 login token GET** 才不报 "Unable to continue login"。

## 二、截屏实证（PNG，均在 evidence/）

**A. 本地编译运行通过截屏（本地 8 编译器矩阵外，额外实跑 GCC 16.2.0 运行输出）**

- `evidence/shot-local-run-6-examples.png` — 6 例一次性编译运行证据汇总（含每例命令与输出）
- `evidence/shot-run-is_swappable-rev192211.png`
- `evidence/shot-run-stof-rev192212.png`
- `evidence/shot-run-arrive_and_wait-rev192213.png`
- `evidence/shot-run-request_stop-rev192214.png`
- `evidence/shot-run-strong_order-rev192215.png`
- `evidence/shot-run-bad_expected_access-rev192217.png`

**B. 网页截屏尝试（诚实说明）**：用 `gopi tool shot --url` 无头 Chromium 抓 cppreference 页面时，`?oldid=` 旧版视图 6 次全被 Cloudflare 挑战页拦截（"Just a moment..." 人机验证），
PNG 里只有验证页没有代码（vision 已核实），已删除这些无效截图。主页 `/w/cpp/types/is_swappable` 仅一次成功加载但为旧缓存（Example 显示 "This section is incomplete"），
**不能作为提交后页面截图**。故提交后页面截图本次**未取得**——受 Cloudflare 限制，不是没试。

**C. 本地文本截屏**：`evidence/shot-run-*.png` 由 `gopi tool text2img` 纯 Go 渲染（非网页截图），每张顶部写页面/revid/本地编译命令，正文为真实运行输出。

## 三、链接清单（供 PM 写进 2026.htm 今日节 + 上传云端）

**cppreference 已提交 7 例（页面 URL + 永久 oldid 链接）：**

1. is_swappable: https://en.cppreference.com/w/cpp/types/is_swappable （oldid 192211: https://en.cppreference.com/w/index.php?title=cpp/types/is_swappable&oldid=192211 ）
2. stof: https://en.cppreference.com/w/cpp/string/basic_string/stof （oldid 192212: .../w/index.php?title=cpp/string/basic_string/stof&oldid=192212 ）
3. barrier::arrive_and_wait: https://en.cppreference.com/w/cpp/thread/barrier/arrive_and_wait （oldid 192213）
4. stop_source::request_stop: https://en.cppreference.com/w/cpp/thread/stop_source/request_stop （oldid 192214）
5. strong_order: https://en.cppreference.com/w/cpp/utility/compare/strong_order （oldid 192215）
6. bad_expected_access: https://en.cppreference.com/w/cpp/utility/expected/bad_expected_access （oldid 192217）
7. common_type<tuple>（revid 192240）: https://en.cppreference.com/w/cpp/utility/tuple/common_type

**12-18 已提交（stack）**：https://en.cppreference.com/w/cpp/container/stack （oldid 191927）

**TSV 路径**：
- `/home/nick/diabloforum/study/2026-12-19/evidence/cppref-new-examples-matrix.tsv`（7 例 × 8 编译器 fsyntax-only rc）
- `/home/nick/diabloforum/study/2026-12-19/evidence/cppref5-matrix8.tsv`（12-18 5 例 × 8 编译器）

**新 bug**：https://github.com/llvm/llvm-project/issues/254375 （open，3 comments，标签 accepts-invalid / clang:frontend / lambda / diverges-from:gcc；godbolt 复现评论 issuecomment-7859766780）

**截屏绝对路径**（HP 机器）：
/home/nick/diabloforum/study/2026-12-19/evidence/shot-local-run-6-examples.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-is_swappable-rev192211.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-stof-rev192212.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-arrive_and_wait-rev192213.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-request_stop-rev192214.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-strong_order-rev192215.png
/home/nick/diabloforum/study/2026-12-19/evidence/shot-run-bad_expected_access-rev192217.png


## 四、社区后续：bad_expected_access 例子被编辑者接受（2026-12-19T10:06–10:15Z）

Space Mission 在本人提交 revid 192217 之上连续做了三次格式整理（实测 action=query rvlimit=8 回读）：

- 192222 2026-12-19T10:06:22Z Space Mission 「/* Example */ in-house formatting and other changes」
- 192223 2026-12-19T10:08:57Z Space Mission 「/* Example */ used full name in preamble」
- 192224 2026-12-19T10:15:49Z Space Mission 「/* See also */ + set of vocabulary types' access exceptions」

即本人所写 Example **被 cppreference 编辑者接受并继续完善**（非回退/删除），可作为例子上游被认可的正面证据。

## Not Done（诚实）
- 网页端提交后页面截图 0 张（Cloudflare 阻断无头浏览器）。

## 五、文件计数与 S3 对账（2026-12-19 21:05 实测）

- 本目录 34 文件（md 5 篇 + evidence 29 文件），431,159 字节。逐文件 curl `https://www.staroceans.com/study/2026-12-19/<path>` 得 34/34 HTTP 200。
- 逐文件 md5 对比：32/34 与本地一致；**2 个 S3 上是旧版**（README.md 与 03-cppref-submissions-with-screenshots.md，因两次更新后未重新上传），需 PM 重传。
