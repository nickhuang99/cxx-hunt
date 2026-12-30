# 05-deduction-guides — 支持

**Feature**: Deduction guides (std::basic_string) — P0433R2
**Why introduced**: P0433R2(C++17) 为 standard library 容器补齐 CTAD guide；basic_string 的 guides (1)(InputIt,InputIt,Alloc)、(2)(basic_string_view,Alloc)、(3)(basic_string_view,size,size,Alloc) 让 class template argument deduction 可用。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guide (1) std::basic_string s(src.begin(), src.end()) → basic_string<char>
- guide (2) std::basic_string s2(sv) → basic_string<char>
- guide (3) std::basic_string s3(sv,1,3) → basic_string<char>；wstring_view 版 → basic_string<wchar_t>
- 隐式 guide: basic_string s5("literal")
- guide (1) 的 char16_t 范围 → basic_string<char16_t>
- 全部用 static_assert(is_same<decltype, ...>) 核对推导类型

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`eb434dd20b54f4a52c21ad01b40be98c` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — guides (1)(2)(3) + 隐式 guide + char16_t 范围，三方推导类型断言通过、输出 md5 一致。
