# p2875r4-polymorphic-allocator-destroy — Undeprecate std::polymorphic_allocator::destroy

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/polymorphic_allocator/destroy.html; ISO [mem.poly.allocator.mem]
- **为什么引入**：destroy() is undeprecated (used to be deprecated in C++20 with the allocator::destroy deprecation); construct/destroy remain in polymorphic_allocator.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp + neg_destroy.cpp: allocate/construct/destroy/deallocate on pmr::polymorphic_allocator<int>. All 3 cc=0 run_rc=0 identical md5 84bc3da1b3e33a18e8d5e1bdd7a18d7a (7|).
- **备注**：gcc==clang==ftlc identical, no deprecation diagnostic from ftlc (none required). __cpp_lib_polymorphic_allocator 201902L all 3.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
