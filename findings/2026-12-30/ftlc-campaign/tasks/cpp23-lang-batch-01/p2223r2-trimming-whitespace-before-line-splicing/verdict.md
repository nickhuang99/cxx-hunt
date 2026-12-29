# p2223r2-trimming-whitespace-before-line-splicing — DIFF

**判定：DIFF**

- **规范**：P2223R2（Trimming whitespaces before line splicing）；cppreference `language/translation_phases.html` phase 2（"backslash immediately followed by zero or more whitespace characters other than new-line followed by the newline character"）；ISO 草案 `cxx-2026-12-02/lex.phases.html` 第 5.2 节 2 段 + `lex.pptoken.html`/2（whitespace = U+0020 space, U+0009 tab, new-line, **U+000B line tabulation**, **U+000C form feed**）。
- **为什么引入**：旧规则下 `\` 与换行之间夹了空白就不算续行（GCC 只给 warning "backslash and newline separated by space"）；C++23 规定拼接前裁掉空白，使这种写法统一成为续行。
- **正面用例**：`case.cpp`（`\\` + 3 空格 + 换行、`\\` + TAB + 换行）：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc=0，md5 28a4041bcf01959aea7c9cb86fa49ba2（`a=1234 b=1000 c=11`）。
- **反例 / DIFF**：`repro_vtab.cpp`（`\\` + U+000B line tabulation + 换行）与 `repro_formfeed.cpp`（`\\` + U+000C form feed + 换行）：**gcc_cc=0 clang_cc=0 ftlc_cc=1**；ftlc 报 `unexpected character '\\'`，gcc/clang 报 warning 后正常拼接（编译成功、run_rc=0）。
- **来源定位**（/tmp/rysana-os-ftlc-04df8fc，HEAD 04df8fc49ed8）：`src/front/lexer.cpp:757 splice_text()` 的 `splice_end` 只跳过 `' '` 与 `'\t'`（`while (r < e && (*r == ' ' || *r == '\t')) ++r;`），未覆盖 U+000B/U+000C —— 而 [lex.pptoken]/2 明确把 U+000B line tabulation、U+000C form feed 列为 whitespace。
- **纵深**：同一批探针在 `-std=c++17`/`-std=c++20` 下 ftlc 也拒（ftlc=1, gcc=0, clang=0），即这是词法器空白定义缺口，不是 C++23 新语法未实现。
- **GitHub 查重**（2026-12-30，repo:rysana-os/ftlc）：`backslash` → 3 hits（#759 glob 转义、#79 Windows 支持、#824 转义格式化）；`line+splicing` → 1 hit（#1025 std::list::merge）；`vertical+tab` → 0；`P2223` → 0。无重复，见 issue-draft.md。
- **判定：DIFF**（gcc=clang 接受并拼成 1234，ftlc 拒绝 → 候选 bug）。
