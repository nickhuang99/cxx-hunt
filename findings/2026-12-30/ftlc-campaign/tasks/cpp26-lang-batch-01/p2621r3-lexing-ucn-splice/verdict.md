# p2621r3-lexing-ucn-splice — P2621R3 DR98: Removing undefined behavior from lexing

**判定：DIFF**

- **规范依据**：P2621R3（DR98，C++98 起追溯）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.phases.html` [lex.phases]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/translation_phases.html`（CWG 表 P2621R3 行：UCN 可由 line splicing / token concatenation 形成）
- **为什么引入**：C++23 前用行拼接拼出 `\u0041` 是 UB；P2621R3 把 UCN 可由 phase-2 行拼接和 token 拼接形成变成合法，让编译器对这类代码有统一行为。
- **正例** `case.cpp`：`"\u00\<换行>41"` 经行拼接形成 UCN `\u0041`，三方 cc=0、run_rc=0、stdout `65`（md5 `767abe6119a018446bcd7627ff8a4f2d`）一致 → 正例支持。
- **反例（DIFF）** `neg_incomplete_ucn.cpp` / `min.cpp`：`"\u004"`、`"\u00\u0041"` 是不完整 UCN（需 4/8 位十六进制）。
  gcc 16.2：`error: incomplete universal character name \u004`（cc=1）；clang 23.1.7：`error: incomplete universal character name`（cc=1）；**ftlc 0.5.5 cc=0，接受并生成二进制**（`"\u004"` 无错误无警告）。
- **根因方向**：ftlc 词法器对 `\u`/`\U` 后不足位数的数字不报错（与既有 P2290R3 空定界转义 `\u{}` 被收同一类词法放宽）。
- **查重**（GitHub API `repo:rysana-os/ftlc`，2026-12-30）：`incomplete+UCN` 0 命中；`universal+character+name+lexer` 0 命中；`universal+character+name` 仅 #701（FTM 宏）；`unicode+escape` #771/#824（debug 格式化，无关）→ **未重复，新候选**。见 `issue-draft.md` / `dedup-search.txt`。
- **结论**：正例=支持，但 ftlc 把不完整 UCN 收下 → **DIFF（候选 bug）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
