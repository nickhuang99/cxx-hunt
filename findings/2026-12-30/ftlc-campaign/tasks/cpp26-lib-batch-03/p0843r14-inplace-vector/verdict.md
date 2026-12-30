# p0843r14-inplace-vector — std::inplace_vector: dynamically-resizable vector with fixed capacity

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/inplace_vector.html; ISO [container.alloc.reqmts]/[inplace.vector]
- **为什么引入**：a fixed-capacity vector that stores elements inline (no heap), with try_push_back returning optional<T&>/nullopt when full (P0843R14), push_back throwing bad_alloc when full.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: inplace_vector<int,4> {1,2,3} push_back(4), size/back/capacity=4, try_push_back when full -> nullopt (r.has_value()==0, size stays 4), push_back when full throws bad_alloc, erase begin, pop_back. gcc=0 ftlc=0 identical md5 e47bad33d83b545d04ef99c0b508295b (4 2 4 4|0 -1 4|1|3 2 4|2 3|); clang23-libstdc++11 cc=1 (no inplace_vector header — not in libstdc++-11), clang16h cc=0 identical.
- **备注**：gcc==ftlc==clang16h identical; clang23 fails only because libstdc++-11 headers lack <inplace_vector>. __cpp_lib_inplace_vector absent ftlc vs 202603L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
