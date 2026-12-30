# p3029r1-span-mdspan-ctad-integral-constant — New CTAD for std::span and std::mdspan with integral constants

**判定：DIFF**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/span/deduction_guide.html; ISO [span.cons]/[mdspan.extents.cons] (maybe-static-ext); P3029R1
- **为什么引入**：an integral_constant argument in span{it,End} or mdspan{ptr, extents...} must become a static extent (span<int,3>, extents<size_t,3,4>) rather than dynamic_extent.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: span{begin(a), integral_constant<size_t,3>{}} must deduce span<int,3>; mdspan(buf, ic<3>{}, ic<4>{}) must deduce mdspan<int, extents<size_t,3,4>>; dynamic size_t boundary still dynamic. gcc=0 run md5 727c5b0d40697e89319467b0cf664c26 (3 3|4 7|3|); clang23-libstdc++11 cc=1 (no mdspan header), clang16h cc=0 identical. **ftlc cc=1: static_assert failed at span line 11**; min.cpp span only fails, min_mdspan.cpp mdspan fails (rank_dynamic=2). gcc probe1/probe2 print 1 ... while ftlc prints 0.
- **备注**：DIFF: (a) std::span CTAD ignores integral_constant — NOT in #810 → new issue draft; (b) std::mdspan CTAD ignores it — already OPEN #810. issue-draft.md + min.cpp + min_mdspan.cpp + dedup-search.txt.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
