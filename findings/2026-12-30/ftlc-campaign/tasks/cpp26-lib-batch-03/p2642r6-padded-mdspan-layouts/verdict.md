# p2642r6-padded-mdspan-layouts — Padded mdspan layouts

**判定：DIFF**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan.html; ISO [mdspan.layout.padding]
- **为什么引入**：layout_left_padded<PaddingValue> / layout_right_padded<PaddingValue> let mdspan index 2D data with stride padding (alignment for SIMD/cache) without losing static extents.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: layout_left_padded<16>::mapping<extents<size_t,3,4>> stride(0)=1 stride(1)=16, layout_right_padded<8> stride(0)=8 stride(1)=1, mdspan with padded mapping md[2,3]=9, required_span_size 51. gcc=0 run md5 dab3a60ccc2226b688aac16a671e55b9; clang23-libstdc++11 cc=1 (no mdspan header), clang16h cc=0 identical. **ftlc cc=1: use of undeclared identifier 'layout_left_padded'**. min.cpp same.
- **备注**：DIFF: mdspan_flat.hpp (04df8fc) declares only layout_right/layout_left/layout_stride (lines 294-296,327) — padded layouts missing. issue-draft.md + min.cpp + dedup-search.txt. __cpp_lib_mdspan absent ftlc → #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
