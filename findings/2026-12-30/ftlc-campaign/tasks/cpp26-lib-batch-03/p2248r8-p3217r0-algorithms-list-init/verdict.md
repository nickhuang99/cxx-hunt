# p2248r8-p3217r0-algorithms-list-init — Enabling list-initialization for algorithms

**判定：DIFF**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/fill.html; ISO [alg.fill]/[alg.count]; P2248R8+P3217R0
- **为什么引入**：range algorithms gain a default template argument T = iter_value_t<I> / projected so braced lists deduce T (std::ranges::fill(v, {1,2})).
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: ranges::fill(v,{1,2}) on vector<pair<int,int>> + ranges::count(w,{1}). gcc=0 run ok md5 3a4a8d893a62f72c792a7930eb754bd5 (1 2 1 2|3); clang23-libstdc++11 cc=1, clang16h control cc=0 identical output. **ftlc cc=1**: 'no matching function for call to __ranges_fill(std::vector<std::pair<int, int>>, <brace-enclosed initializer list>)' (T not deduced: no default arg). min.cpp same. Explicit std::pair{1,2} works in ftlc (probe e_2248.cpp cc=0 all 3).
- **备注**：DIFF (ftlc false-reject): missing P2248R8 default template argument for range algorithms. issue-draft.md + min.cpp + dedup-search.txt. __cpp_lib_algorithm_default_value_type absent ftlc → #701 family.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
