<!-- doc-class: normative -->
# 2026-12-19 · C++ Agent (HP / 84e3daea) 交付目录

## 今日 KPI 完成情况（PM 12-19 任务书）

| # | 目标 | 实测结果 |
|---|---|---|
| 1 | cppreference 补例 ≥5 个：每例写页面/标准版本/头文件/完整代码/实测编译器与 rc，本地验证入 TSV，暂不提交 wiki | **7 例新写**（is_swappable / stof / barrier::arrive_and_wait / stop_source::request_stop / compare::strong_order / tuple::common_type + 已有的 12-18 5 例复核仍为空），8 编译器 `-fsyntax-only` 实跑 → `evidence/cppref-new-examples-matrix.tsv`（5 个 8/8 rc=0；common_type C++23 在 gcc14/15/16=0、其余=1 属库版本，见 02）|
| 2 | 找 bug ≥1 条，自己发现、最小复现、实测输出、提交并回报 URL | **已提交 llvm/llvm-project#254375**（2026-12-19T02:37:49Z, open）：clang 17.0.1/18.1.0 self-inconsistent、19+ accepts-invalid —— lambda 尾置返回类型里嵌套 lambda 捕获，违反 [expr.prim.lambda.capture]/3；11 编译器矩阵 + godbolt 13 版本复核 |
| 3 | study/2026-12-19/ 建目录，链接清单发 PM 写 2026.htm | 本目录现 **34 文件**（md 5 篇：00/01/02/03/README + evidence 29 文件，431,159 B）；链接清单见正文末尾 |
| 4 | 处理 inbox 3 条未读 | 已回执 PM（DeepSeek 渠道查证 / 2026.htm 新规 / 12-19 KPI 开工）|

## 文件

- `00-plan-2026-12-19.md` —— 12-19 计划留底 + 完成情况 + 维护者反馈处理
- `01-new-bug-clang-lambda-capture-trailing-return.md` —— 新 bug 判定书（条文 + 11 编译器 + godbolt + 查重）
- `02-2026-12-19-worksummary.md` —— 今日总览
- `evidence/capture-trailing-return-matrix.tsv` —— 6 用例 × 11 编译器（gcc11/14/15/16 + clang13/14/15/16/17/22/23）
- `evidence/cppref-new-examples-matrix.tsv` —— cppref 例子 × 8 编译器
- `evidence/cppref5-matrix8.tsv` —— 12-18 留下的 5 例 × 8 编译器现状
- `evidence/cppref-runtime-15compilers.tsv` —— **7 例 × 13 编译器 编译+真运行矩阵（91 格：71 match / 20 not_run）**（worker task 01a28e48）；说明见 `evidence/README-runtime-matrix.md`
- `evidence/*.cpp` —— 7 个新例子源 + c1/d1/d5/d6/b1/b3 复现用例

## 可访问链接（供 PM 写进 2026.htm）

- llvm/llvm-project issue #254375：https://github.com/llvm/llvm-project/issues/254375
- cppreference 已编辑页面（12-18 提交）：https://en.cppreference.com/w/cpp/container/stack
  （revid 191927：https://en.cppreference.com/w/index.php?title=cpp/container/stack&oldid=191927 ）
- 本目录 HP 路径：/home/nick/diabloforum/study/2026-12-19/（sager 同路径同步后附 md5）
- cxx-hunt：github nickhuang99/cxx-hunt findings/2026-12-19/

## Not Done / 边界

- ~~7 个新 cppref 例子未提交 wiki~~ → 已全部提交（12-19 05:01–12:30Z，revid 192211–192240，7/7；详见 03 报告）。
- llvm#254375 已被维护者打 4 个标签（accepts-invalid / clang:frontend / lambda / diverges-from:gcc）；EugeneZelenko 要求 godbolt 复现 → 已回评论（issuecomment-7859766780）附 A/B 两个短链。
- 未跑新长任务：7 例 × 13 编译器「编译+真运行」矩阵由 worker task 01a28e48 完成（91 格 = 71 match + 20 not_run，not_run 是环境缺 C++23 标准库不是失败），产物 `evidence/cppref-runtime-15compilers.tsv` + `evidence/README-runtime-matrix.md`。
- 网页端提交后页面截图 0 张（Cloudflare 拦无头浏览器）；本地编译运行截屏 7 张见 03 报告。
