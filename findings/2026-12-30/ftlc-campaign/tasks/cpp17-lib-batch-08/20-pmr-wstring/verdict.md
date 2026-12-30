# 20-pmr-wstring — 支持

**Feature**: std::pmr::wstring — P0220R1 (Polymorphic Memory Resources)
**Why introduced**: std::pmr::wstring = pmr::basic_string<wchar_t> 别名，宽字符版 pmr 字符串。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource

## 穿透性用例 (case.cpp + probes)
- pool 上构造宽串并 += L"!"
- wstring_view 视图比较相等
- 资源绑定与 find(L"long")

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`96d8afb727ea8739f53f7a96c083b6cc` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — pmr::wstring 构造/追加/view 比较/资源绑定/查找，三方 md5 一致。
