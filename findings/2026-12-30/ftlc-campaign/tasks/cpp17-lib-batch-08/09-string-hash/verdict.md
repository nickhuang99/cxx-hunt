# 09-string-hash — 支持

**Feature**: std::hash<std::basic_string> — P0220R1 / LWG 2117
**Why introduced**: std::hash<std::basic_string> 的四个特化 (char/char16_t/char32_t/wchar_t) 让 string 可作为无序容器键；C++17 新增 pmr 等 allocator 模板化特化（hash<basic_string<char,char_traits<char>,A>>）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/hash.html

## 穿透性用例 (case.cpp + probes)
- 同内容 string hash 相等；大小写不同 hash 不等
- wstring/u16string/u32string hash 确定性
- 空串 hash 相等
- unordered_map<string,int> 插入/查找
- 内嵌 NUL 的 string("a\0b",3) 与 ("a\0c",3) hash 不同
- 复制后的 string 与源 hash 相等

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`06f74e57ccf6889b650a7431a8ae6d1b` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 四字符类型 string hash、unordered_map、内嵌 NUL 区分，三方 md5 一致。
