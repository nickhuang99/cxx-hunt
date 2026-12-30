# 13-u16string-view — 支持

**Feature**: std::u16string_view — N3921 / P0220R1
**Why introduced**: u16string_view = basic_string_view<char16_t>，为 UTF-16 字符串提供同样的非拥有视图；C++17 起有别名、operator""sv(u16) 字面量与全过程查找。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 别名 static_assert: u16string_view == basic_string_view<char16_t>
- 由 u16string 构造、size/substr、首码元值
- u"lit"sv 字面量长度
- 查找/比较等基础访问

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`9ee595f5e5ac02a0692bc38ac05506e5` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 别名、构造、substr、首码元、u16 字面量，三方 md5 一致。
