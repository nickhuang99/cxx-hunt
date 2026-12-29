# FTLC 上游 issue（2026-12-30 提交，nick 授权「有把握就提，能修就修」）

| # | 标题 | 状态 | URL |
|---|---|---|---|
| 1180 | C++: valid array parameter with decltype-in-template parameter type is rejected as "creating array of 'void'" | open, 1 comment | https://github.com/rysana-os/ftlc/issues/1180 |
| 1181 | C++: explicit specialization of a member function template with decltype(lambda) template argument is rejected | open, 0 comments | https://github.com/rysana-os/ftlc/issues/1181 |
| comment 8196930818 | 1180 的根因 + 补丁 + 验证 | 2026-12-29T19:15:32Z | https://github.com/rysana-os/ftlc/issues/1180#issuecomment-8196930818 |

## 根因与修复（1180，已本机实测）
- 根因：`src/front/parse_decls.cpp:1106` `in_pattern_` 分支把模板模式解析期出现的 `decltype(...)`（非 dependent，如 `decltype(1)`、`decltype([]{})`）一律吞掉并把 base 留成占位 `void_type`，实例化时 `declared_array()`（parser_state.cpp:415）报 `creating array of 'void'`。
- 修法：`dep` 为假且后面不是 `::` 时把 `pos_` 回退到 `decltype` 记号，让下面普通的 decltype 分支正常解析出真实类型（补丁 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-gcc-bugs/patch/0001-fix-decltype-in-template-pattern.patch`，~9 行）。
- 验证：源码 clone `/tmp/rysana-os-ftlc-04df8fc`（master 04df8fc = 0.5.5）用 ftlc 自举 `src/unity.cpp -static -o build/fix1`：复现用例 rc 1→0；变体（`decltype([]{}) s[4]`、`(*s)[sizeof(T)] = nullptr`、`decltype(1) (*s)[4]`）全部由错转 0；非法 `void f(void x[4])` 仍 rc=1；`src/tools/train` 下 53 个程序改前改后编译 rc 全一致（diffs=0）；hello/iostream/vector/C++23 探针仍编译运行正常。
- 说明：1181 也复现于 `decltype(1)`（非 lambda 专属）→ 同族。未修（时间关系，未定位到 qual_class_ 分支哪一步把显式特化当成员变量）。上游未回复（查时 1180 comments=1）。

## nick 在邮件里问的三件事（已回信）
1. 怎么提：GitHub issue —— 仓库有 ISSUE_TEMPLATE/bug.md，用 GitHub API 提交（token 在 /home/nick/.git-credentials，账号 nickhuang99），无需 email。issue 编号现 1180/1181（提交前 1166 个 open issue）。
2. 怎么修：源码 clone（3MB）→ `ftlc src/unity.cpp -static -o build/stage1` 自举（17.8s）；改 `parse_decls.cpp` 后重新自举即得修好的 ftlc（本机已验证）。可提 PR。
3. 项目多久：GitHub API 现查 created_at 2026-12-25T16:00:50Z（5 天），首个 release 0.4.22 2026-12-25T19:19:34Z，到 0.5.5 2026-12-29T14:02:16Z 共 13 个 release；commits 13 页×~4；open_issues 671，subscribers 13，watchers 2033。
