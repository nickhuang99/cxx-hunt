# 19-pmr-u32string — 支持

**Feature**: std::pmr::u32string — P0220R1 (Polymorphic Memory Resources)
**Why introduced**: std::pmr::u32string = pmr::basic_string<char32_t> 别名，UTF-32 版 pmr 字符串。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource

## 穿透性用例 (case.cpp + probes)
- pool 上构造 u32 长串并 += U"!"
- u32string_view 视图比较相等
- 资源绑定与 find(U"long")

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`36f45dbb358eaee91cdfaa46996997e0` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — pmr::u32string 构造/追加/view 比较/资源绑定/查找，三方 md5 一致。
