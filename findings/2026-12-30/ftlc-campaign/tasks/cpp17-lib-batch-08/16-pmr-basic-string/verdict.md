# 16-pmr-basic-string — 支持

**Feature**: std::pmr::basic_string — P0220R1 (Polymorphic Memory Resources)
**Why introduced**: P0220R1(C++17) 引入 polymorphic_allocator 与 pmr::basic_string 别名，让字符串的内存资源可在运行时替换，同一容器类型共享不同分配策略。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource

## 穿透性用例 (case.cpp + probes)
- 别名 static_assert: pmr::basic_string<char> == basic_string<char,...,pmr::polymorphic_allocator<char>>
- monotonic_buffer_resource 作为资源构造长串（堆路径）
- 拷贝构造继承 allocator 的资源（resource()==&pool）
- += 后内容正确
- 默认构造的 pmr::basic_string 资源 == get_default_resource()
- 短串（SSO 路径）资源仍是 pool

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`3bcf0baf649e2831a34aa96dbeb01d47` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 别名、资源绑定（长串堆 + 短串 SSO）、拷贝继承资源、默认资源，三方 md5 一致。
