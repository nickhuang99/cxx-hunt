# 07-sv-operator-cmp — 支持

**Feature**: operator==,!=,<,<=,>,>= (std::basic_string_view) — N3921 / P0220R1
**Why introduced**: string_view 是视图不是容器，C++17 为其提供全套比较运算符，语义按 traits::compare 再按长度（[string.view.comparisons]），且全部 constexpr。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/operator_cmp.html

## 穿透性用例 (case.cpp + probes)
- constexpr static_assert: == != < <= > >= 六种
- 前缀长度不同: "ab" < "abc"；空 view < 非空
- 内嵌 NUL 的 view 比较: "a\0c" vs "a\0d"，"a\0" vs 更长
- 空 view == 空 view，空 view < "a"
- 运行时混合检查所有六种运算符的真值表

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`0fc0ef1b7748639d2f4e548914c5402c` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 六种运算符 + 前缀/空串/内嵌 NUL 边界，constexpr 与运行时都三方一致。
