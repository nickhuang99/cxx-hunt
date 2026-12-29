# p2201r1-remove-mixed-wide-string-literal-concatenation — DIFF

**判定：DIFF**

- **规范**：P2201R1（Removing mixed wide string literal concatenation）；cppreference `language/string_literal.html` Concatenation 段（since C++23: "Any other combination is ill-formed."）；ISO 草案 `cxx-2026-12-02/lex.string.html` 第 7 段：**相邻 string-literal 序列中只能有一个 unique encoding-prefix**，Table 13 列出合法组合。
- **为什么引入**：C++11 前普通串相邻宽串是 UB，C++11 后变成 conditionally-supported（实现定义语义），C++23 一律判为 ill-formed。
- **正面用例**：`case.cpp`（同 kind 拼接 `"a" "b" "c"` 与 `L"x" L"y"`）：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc=0，md5 79f5f79fe06b175195c51bb4fba95e88（`abc 2 xy`）。（另测 Table 13 合法形式 `L"a" "b"`：gcc_cc=0 clang_cc=0 ftlc_cc=0，运行输出 `1 a b` 一致）
- **反例 / DIFF**：`ext_mixed_concat_accepted.cpp`（`U"a" u"b"`）与 `ext_mixed_L_u8.cpp`（`L"a" u8"b"`）：**gcc_cc=1 clang_cc=1 ftlc_cc=0**。gcc 报 `error: concatenation of string literals with conflicting encoding prefixes`；clang 报 `error: unsupported non-standard concatenation of string literals`；ftlc 静默接受（rc=0）且运行通过。
- **纵深**：同样行为在 `-std=c++20` 下也成立（`U"a" u"b"`：gcc/clang=1，ftlc=0）——是词法/翻译期 5 的 encoding-prefix 校验缺口，不是 C++23 新语法误判。`L"a" "b"`（Table 13 合法形式）三方均接受（0/0/0）。
- **GitHub 查重**（2026-12-30）：`string+literal+concatenation` → 0；`encoding+prefix` → 1（#768 chrono::parse 无关）；`conflicting+encoding` → 0；`mixed+string` / `wide+string+literal` 前次查询被 rate limit 打断，未计入结论。无重复，见 issue-draft.md。
- **判定：DIFF**（gcc=clang 拒绝，ftlc 接受 → 候选 bug）。
