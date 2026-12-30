# 02-string-operator-basic-string-view — 支持

**Feature**: operator basic_string_view (std::string → std::string_view 隐式转换) — N3921 / P0220R1
**Why introduced**: std::basic_string::operator basic_string_view() (C++17, constexpr since C++20) 让 string 可以隐式转换为 string_view，避免拷贝直接给接受 string_view 的 API 传 string。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/operator_basic_string_view.html

## 穿透性用例 (case.cpp + probes)
- 隐式转换: string_view sv = s，data()/size() 与 s 相同（零拷贝）
- 实参传递: take(std::string_view) 直接传 std::string；pick(s) 返回值 view
- const std::string → std::string_view 与 == 比较
- std::wstring → std::wstring_view 的宽字符版本
- 空串: empty()==1 且 data()==empty.data()
- 字符串 mutate 后 view 看到新内容（同一缓冲）

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`650f31e18043a331f99ef3f413d1c89a` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 隐式转换、按值传参、const、wstring、空串、mutate 后可见六项一致，三方 md5 相同。
