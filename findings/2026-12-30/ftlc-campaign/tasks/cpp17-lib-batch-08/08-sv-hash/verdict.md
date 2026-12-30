# 08-sv-hash — 支持

**Feature**: std::hash<basic_string_view> — N3921 / P0220R1
**Why introduced**: C++17 为 string_view 的 5 个实例提供 std::hash 特化，使 string_view 能作为 unordered_* 的键；并要求 hash<string_view>(sv(s)) == hash<string>(s)。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/hash.html

## 穿透性用例 (case.cpp + probes)
- hash<string_view>(sv) == hash<string>(s)（标准保证）
- 同内容不同对象 hash 相等（确定性）
- wstring_view/u16string_view/u32string_view 与对应 string 的 hash 相等
- 空 view hash 相等
- unordered_set<string_view> 插入/查找（重复插入不增长）
- 不同内容 hash 不等

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`c8874a5ffd670989f5d463b778ef8db3` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — string/wstring/u16/u32 四个 view 的 hash 与其 string hash 相等、unordered_set 行为正确，三方 md5 一致。
