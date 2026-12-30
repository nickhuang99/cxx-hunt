# 15-wstring-view — 支持

**Feature**: std::wstring_view — N3921 / P0220R1
**Why introduced**: wstring_view = basic_string_view<wchar_t>，把 string_view 的动机（零拷贝只读视图）带到宽字符；C++17 给出别名、L"lit"sv 与完整成员。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 别名 static_assert: wstring_view == basic_string_view<wchar_t>
- 由 wstring 构造、size/substr、首码元值
- L"lit"sv 字面量长度
- 查找/比较

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`21348f3c90e5644ad6ee219ec09555b2` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 别名、构造、substr、首码元、w 字面量，三方 md5 一致。
