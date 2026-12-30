# 18-pmr-u16string — 支持

**Feature**: std::pmr::u16string — P0220R1 (Polymorphic Memory Resources)
**Why introduced**: std::pmr::u16string = pmr::basic_string<char16_t> 别名，把运行时内存资源支持扩展到 UTF-16 字符串。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource

## 穿透性用例 (case.cpp + probes)
- pool 上构造 u16 长串并 += u"!"
- u16string_view 视图比较相等
- get_allocator().resource()==&pool
- find(u"long") 命中位置

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`36f45dbb358eaee91cdfaa46996997e0` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — pmr::u16string 构造/追加/view 比较/资源绑定/查找，三方 md5 一致。
