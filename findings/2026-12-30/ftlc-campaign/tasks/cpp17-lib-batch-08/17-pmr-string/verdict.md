# 17-pmr-string — 支持

**Feature**: std::pmr::string — P0220R1 (Polymorphic Memory Resources)
**Why introduced**: std::pmr::string 是 pmr::basic_string<char> 的别名；本条目验证它在运行时资源池上的构造、查找、追加、移动都工作。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource

## 穿透性用例 (case.cpp + probes)
- pool 上构造长串, size/substr/find
- append(3,'!') 后 size 增长、资源绑定不变
- 移动构造到 pmr::string 后保留内容

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`efb7ff72ebf91b86fb207bd384cea9db` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — pmr::string 构造/查找/追加/移动，资源绑定正确，三方 md5 一致。
