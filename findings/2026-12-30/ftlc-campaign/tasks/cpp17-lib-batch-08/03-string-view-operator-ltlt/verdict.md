# 03-string-view-operator-ltlt — 支持

**Feature**: operator<<(std::basic_string_view) — N3921 / P0220R1
**Why introduced**: string_view 没有任何"能打印"的成员（不是容器），C++17 为其提供成员外 operator<<，按 FormattedOutputFunction 规则输出字符序列并支持 width/padding。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/operator_ltlt.html

## 穿透性用例 (case.cpp + probes)
- 普通输出: ostringstream << string_view == "abc"
- std::setw(6) + setfill('.') 右对齐填充: "...abc"，输出后 width() 复位为 0
- std::left + setw(5): "abc  " 左对齐
- 内嵌 NUL 的 string_view("a\0b",3): 用 rdbuf()->sputn 写满 3 字节（输出长度 3）
- wostringstream << wstring_view(L"wide"): 4 字符
- 空 string_view: 输出 0 长度，不抛异常

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`9174fada5626f65d9a463c9c5c2b030c` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 普通/填充/左右对齐/内嵌 NUL/宽字符/空 view 六项，三方 md5 一致（含 width 复位）。
