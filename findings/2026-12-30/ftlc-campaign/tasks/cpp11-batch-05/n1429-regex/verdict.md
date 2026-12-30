# N1429 — Regular expressions library

**判定：支持**

- **规范**：N1429（C++0x Regular Expressions）；C++11 [re]（28.11 Regular expressions）；cppreference `regex.html`、`regex/regex_match.html`。
- **为什么引入**：把正则表达式（ECMAScript 语法）作为标准库组件提供：`basic_regex`、`regex_match/search/replace`、`match_results`、`regex_iterator`、`regex_error`。
- **用例**：`case.cpp` —— ECMAScript 语法 `[a-z]+(\d+)`：`regex_search` 捕获组 `sub1=123`、`position()=0`；`regex_match` 不匹配整串；`regex_replace` 回填 `$1`；`sregex_iterator` 计数 2；非法 `("([a-z]")` 抛 `regex_error code=5`（error_brack）；`regex::icase` 大小写不敏感。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run=0，md5 b626e58845ce，三方逐字节相同。
- **边界探针** `probe_posix_grammar.cpp`（`std::regex("a+", std::regex::extended)`）：gcc/clang `extended-compiled match=1`，ftlc `extended threw code=11` —— ftlc **文档化不支持 POSIX 语法**（`src/rt/prelude/regex.hpp:131`；docs/differences.md:90；known issue #727，已 closed completed 但行为仍在 0.5.5）。属 documented limitation，不另开 issue；本 feature 主用例走 ECMAScript，三方一致 → `支持`。
- **判定：支持**（POSIX 语法子项：ftlc 不支持，documented/#727）。
