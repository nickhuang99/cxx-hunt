# 12-string-view — 支持

**Feature**: std::string_view (别名 + 成员穿透) — N3921 / P0220R1
**Why introduced**: std::string_view 是 basic_string_view<char> 的别名（P0220R1）；本条目验证别名以及 C++17 视图成员的完整实现：substr/find/rfind/compare/remove_prefix/remove_suffix/copy/front/back/""sv 字面量。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 别名 static_assert: string_view == basic_string_view<char>
- "hello world"sv 字面量（operator""sv，namespace string_view_literals）
- find / rfind / find_first_of / npos
- compare 与 substr(6)
- remove_prefix(2)/remove_suffix(1) 后内容与 size
- copy(out,3,1) 返回拷贝数并写入 out；length/max_size
- front/back 与 == 字面量比较

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`6d1babb7bfaf3c828032b662175e2a24` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 别名 + ""sv 字面量 + find/rfind/compare/substr/remove_prefix/copy 全穿透，三方 md5 一致。
