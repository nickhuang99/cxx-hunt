# 14-u32string-view — 支持

**Feature**: std::u32string_view — N3921 / P0220R1
**Why introduced**: u32string_view = basic_string_view<char32_t>，为 UTF-32 字符串提供非拥有视图（C++17 起别名与 U"lit"sv 字面量）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 别名 static_assert: u32string_view == basic_string_view<char32_t>
- 由 u32string 构造、size/substr、首码元值
- U"lit"sv 字面量长度
- 比较与访问

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`755b0025e8bc48a07c24f2fefa0ff7a9` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 别名、构造、substr、首码元、u32 字面量，三方 md5 一致。
