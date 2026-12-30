# 11-constructor — 支持

**Feature**: (constructor) std::basic_string — N3921 / P0220R1
**Why introduced**: C++17 为 basic_string 增加两个 StringViewLike 模板构造（[string.cons] (9),(10)），让 std::string 可以直接从 string_view 构造并带 pos/count 切片；(1)(3)(4)(6)(7)(11)(12) 等为既有重载。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/basic_string.html

## 穿透性用例 (case.cpp + probes)
- (3) count+char: string(3,'x')
- (4) InputIt 对: string(b.begin()+1, b.end())
- (6) ptr+count: string("abcdef",3) 与 ("abcdef",2)
- (9) explicit StringViewLike: string sv("view-like") → string e(sv)
- (10) StringViewLike + pos + count: string f(sv,2,4) → "ew-l"
- 花括号 init-list、拷贝构造、移动构造（源清空）
- (10) pos > size 抛 std::out_of_range（异常路径）

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`5f2c4cd8d3691d9ae07a13cea9d27f0f` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — (3)(4)(6)(7)(9)(10)(11)(12) 与 init-list、out_of_range 异常路径，三方 rc=0、md5 一致。
