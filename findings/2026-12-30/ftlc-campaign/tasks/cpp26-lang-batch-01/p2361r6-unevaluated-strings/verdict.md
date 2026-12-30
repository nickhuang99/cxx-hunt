# p2361r6-unevaluated-strings — P2361R6 Unevaluated strings

**判定：DIFF**

- **规范依据**：P2361R6（C++26）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.string.uneval.html` [lex.string.uneval]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`（unevaluated string: no encoding-prefix; 只许 simple escape/UCN，numeric/conditional escape 是 ill-formed）
- **为什么引入**：把 static_assert / attribute 里的字符串字面量统一为「unevaluated string」：不能带编码前缀、不能含数字转义，暴露之前被忽略的笔误。
- **正例** `case.cpp`：`static_assert(1==1, "plain message")` / `"escaped\u00e9"` / P2741R3 消息对象 `Msg{}` / `[[deprecated("...")]]` / `[[nodiscard("...")]]` 三方 cc=0、run_rc=0、stdout `7`（md5 `84bc3da1b3e33a18e8d5e1bdd7a18d7a`）一致。
- **反例 1（DIFF）** `neg_prefix.cpp` / `min.cpp`：`static_assert(true, L"w")`——unevaluated string 不得带编码前缀（[lex.string.uneval]/1）。
  gcc 16.2：`error: a wide string is invalid in this context`（cc=1）；clang 23.1.7：`error: an unevaluated string literal cannot have an encoding prefix`（cc=1）；**ftlc 0.5.5 cc=0**。
- **反例 2（仅 clang 拒）** `neg_numeric_escape.cpp`：`static_assert(true, "\x41")`——clang cc=1（`invalid escape sequence '\x41' in an unevaluated string literal`），gcc 16.2 默认只 warning（不加 `-pedantic-errors` 时 cc=0），ftlc cc=0 → gcc≠clang，**不构成 DIFF**，如实记录。
- **查重**：`unevaluated+string+literal` 1 命中 #701（FTM 宏，无关）→ 未重复。
- **结论**：正例=支持，ftlc 收下带编码前缀的 unevaluated string → **DIFF（候选 bug）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
