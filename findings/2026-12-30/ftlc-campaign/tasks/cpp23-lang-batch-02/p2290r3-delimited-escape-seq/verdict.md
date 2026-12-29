# p2290r3-delimited-escape-seq — 支持（正例三方同）但 ftlc 放宽空定界转义

**判定：DIFF**（正例三方一致；`neg_empty_hex/oct/ucn.cpp` 是 gcc=clang 拒、ftlc 收 → 候选 bug）

- **规范**：P2290R3（Delimited escape sequences）；cppreference `language/escape.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/escape.html`，`\o{ n... }`、`\x{ n... }`、`\u{ n... }` (since C++23)）。
- **为什么引入**：C++23 前 `\x` 后跟多少十六进制位由实现决定（`\x414` 会吞多位），`\u` 只能写 4 位、`\U` 8 位；P2290R3 用花括号定界（`\x{41}`、`\u{1F600}`、`\o{101}`），消除歧义并允许任意位数。
- **用例**：`case.cpp`：`"\x{41}\o{101}\u{42}"`、`"\u{1F600}"`（UTF-8 首字节 0xF0 0x9F）、`u8"\x{43}\u{00e9}"` —— 三方 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。`probe_hex_ucn_four.cpp`：`\x{41}`/`\u{41}` 同样三方一致。
- **反例（DIFF）** 空定界转义 `\x{}` / `\o{}` / `\u{}`（`neg_empty_hex.cpp`、`neg_empty_oct.cpp`、`neg_empty_ucn.cpp`）：
  - gcc 16.2 cc=1 `error: empty delimited escape sequence`；clang 23.1.7 cc=1 `error: delimited escape sequence cannot be empty`；
  - **ftlc 0.5.5 cc=0**（`\x{}`/`\o{}` 求值为零字节空串，`\u{}` 保留字面文本 `u{}` 且运行 rc=117）。
  - 根因（源码）：`src/front/lexer_raw.cpp:920-937` `escape()` 的 `case 'o':` 与 `case 'x':` 循环 `for (++p; p < end && isdigit...; ++p)` 共用一个循环体，**循环体为空**（逗号表达式只做大括号体 `++p`），花括号内 0 个数字时不检查直接 `return 0`；`\u{}` 的 `ucn()`（`lexer_raw.cpp:800-820`）有 `q == p + 2` 空检查但 `escape()` 未走到它（同样没报错）。
- **别例（三方差异，非 ftlc 独有）**：`probe_o_digit8.cpp`（`\o{8}`）gcc/clang cc=1 拒、ftlc cc=0；`probe_u_out_of_range.cpp`（`\u{110000}`）gcc 警告+cc=0、clang cc=1、ftlc cc=0 —— 属范围检查宽松（与空定界同一处缺检查）。
- **查重**（GitHub API，2026-12-30）：`delimited+escape` 0；`empty+delimited` 0；`escape+sequence+empty` 0；`empty+escape` 4（#992/#411/#789/#701 无关）；`invalid+escape` 1（#411）；`hex+escape` 2（#771/#824 是 std::format 转义）。**无重复** → 可提新 issue，见 `issue-draft.md`。
- **判定：DIFF**（合法用法三方一致；空定界转义 ftlc 接受而 gcc=clang 拒绝）。
