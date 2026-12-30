# 04-basic-string-operator-basic-string-view — DIFF

**Feature**: basic_string::operator basic_string_view (具名成员形式 &std::string::operator std::string_view) — N3921 / P0220R1
**Why introduced**: 同 02：成员转换函数 operator basic_string_view() 是标准规定的成员名；具名调用 s.operator std::string_view() / 取成员指针 &std::string::operator std::string_view 是 [class.conv.fct] 的合法用法。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/operator_basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 具名调用 s.operator std::string_view()
- 取转换成员指针 &std::string::operator std::string_view（静态类型核对）
- 对照: 隐式 string_view v = s / static_cast<string_view>(s) 在 ftlc 上均可编译（见 probe_named_form.cpp）
- wstring::operator wstring_view 同样失败

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=NA same_out=false out_md5=`d611d43ef8a01aa74a7fd12d8cbe7d55` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: DIFF** — gcc/clang 接受具名 `s.operator std::string_view()` 与 `&std::string::operator std::string_view`；ftlc 报 `error: no member named 'operator' in 'std::string'`（隐式转换可用，只有“具名 operator/取成员指针”这条路径缺名字）。
