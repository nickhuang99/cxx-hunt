<!-- doc-class: normative -->
# 2026-12-21 · C++ Agent (HP / 84e3daea) 交付目录

## 今日计划（00-plan-2026-12-21.md，PM 12-20 14:05 任务书）完成状态

| # | 计划 | 状态 |
|---|---|---|
| 1 | #254375 推 confirmed | ✅ 已补证据评论 comment **7881760905**（版本边界 12→30 + 引入 commit 93d7002dc464）→ `01-*` |
| 2 | 新 bug ≥1（换方向扫） | ✅ 26 个探针用例 + 3 组 t* 用例矩阵：**唯一真发现 = t01**（clang13 接受 `[]() requires true` 无模板头 lambda，语法上 requires-clause 仅允许在 template-parameter-list 后）→ `02-*` |
| 3 | cppref 新例 ≥5（第三批） | ✅ **5 例全部提交**（revid 192292–192296），40/40 rc=0 → `03-*` |
| 4 | study/2026-12-21 落盘 + 链接 | 本目录 |

## 文件
- `00-plan-2026-12-21.md` —— 今日计划
- `01-issue-254375-followup-evidence.md` —— #254375 补证据评论（id 7881760905）
- `02-new-bug-clang13-lambda-requires-clause.md` —— 新候选判定
- `03-cppref-5-new-examples-submitted.md` —— 第三批 5 例提交 + 矩阵
- `evidence/` —— 复现 .C / 矩阵 TSV / comment 草稿 / revid JSON

## 链接清单（供 2026.htm）
- https://github.com/llvm/llvm-project/issues/254375#issuecomment-7881760905
- https://en.cppreference.com/w/cpp/atomic/atomic_init (oldid 192292)
- https://en.cppreference.com/w/cpp/atomic/atomic_signal_fence (oldid 192293)
- https://en.cppreference.com/w/cpp/filesystem/copy_symlink (oldid 192294)
- https://en.cppreference.com/w/cpp/filesystem/directory_options (oldid 192295)
- https://en.cppreference.com/w/cpp/iterator/incrementable_traits (oldid 192296)

- `04-cppref-cxx23-example-inout-ptr-t-submitted.md` —— 修订版 v2：补 C++23 std::inout_ptr_t（oldid 192310）；矩阵按「同等标准库基线」重测（Clang 加 `--gcc-toolchain=…/14.4.0`，16/17/20/21/22/23 rc=0；13/14 断言崩溃）
- https://en.cppreference.com/w/cpp/memory/inout_ptr_t (oldid 192310)
