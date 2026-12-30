# 06-basic-string — 支持

**Feature**: std::basic_string (成员全览穿透用例) — N3921 / P0220R1
**Why introduced**: std::basic_string 是字符串类的本体；本条目验证 C++17 下常用成员（push_back/insert/erase/find/substr/compare/resize/append/pop_back/at/operator+/npos）在 ftlc 内嵌镜像里是完整实现。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/basic_string.html

## 穿透性用例 (case.cpp + probes)
- +=/push_back/insert/erase 串联后的内容与 size
- find 命中与 npos（std::string::npos == size_t(-1)）
- substr / compare / reverse / front / back
- operator+ 与 resize/append(3,'x')
- clear 后 empty(); 空串 pop_back 加了 !empty() 保护（空串 pop_back 是 UB）
- 非空串 pop_back、substr 拼接、at() 边界内访问

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`7ae19e29aff0d0d89cc87d055ce6ef1b` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 成员全览穿透用例三方 rc=0、md5 一致（注意：空串 pop_back 是 UB，用例已加保护）。
