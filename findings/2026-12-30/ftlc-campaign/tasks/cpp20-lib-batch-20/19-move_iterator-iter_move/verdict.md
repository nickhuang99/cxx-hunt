# 19-move_iterator-iter_move — iter_move(std::move_iterator) / ranges::iter_move — `-std=c++20 -O0`

**判定：支持**

- **feature**：iter_move(std::move_iterator) / ranges::iter_move（C++20 行）
- **page**：cppreference `cpp/iterator/move_iterator/iter_move`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/move_iterator/iter_move.html）；规范/提案：P0896R4 C++20
- **为什么引入**：iter_move 对 move_iterator 返回右值引用，使 move_iterator 实现移动语义。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 19-move_iterator-iter_move-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=2539517d090eb7e13f0463accb397eb8 out=deref=abc|moved=abc,0|rv=5|crv=1|~
   gcc   run_rc=0 md5=2539517d090eb7e13f0463accb397eb8 out=deref=abc|moved=abc,0|rv=5|crv=1|~
   clang run_rc=0 md5=2539517d090eb7e13f0463accb397eb8 out=deref=abc|moved=abc,0|rv=5|crv=1|~
```
- **依据/备注**：case.cpp 测 rvalue 引用类型 static_assert、实际移动字符串、普通迭代器、const 迭代器；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
