# 17-move_iterator-operator==-sentinel — operator==(move_iterator, move_sentinel) — `-std=c++20 -O0`

**判定：支持**

- **feature**：operator==(move_iterator, move_sentinel)（C++20 行）
- **page**：cppreference `cpp/iterator/move_iterator/operator_cmp2`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/move_iterator/operator_cmp2.html）；规范/提案：P0896R4 C++20
- **为什么引入**：让 move_iterator 可以用 move_sentinel 作为哨兵比较，支持范围 for 语义。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 17-move_iterator-operator==-sentinel-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=dea5ec7900286efb743e42e0846d914c out=fwd=falsetrue|rev=falsetrue|ne=truefalse|sum=6|het=truefalse|~
   gcc   run_rc=0 md5=dea5ec7900286efb743e42e0846d914c out=fwd=falsetrue|rev=falsetrue|ne=truefalse|sum=6|het=truefalse|~
   clang run_rc=0 md5=dea5ec7900286efb743e42e0846d914c out=fwd=falsetrue|rev=falsetrue|ne=truefalse|sum=6|het=truefalse|~
```
- **依据/备注**：case.cpp 测正向/反向 ==、由 == 重写的 !=、遍历求和、异构 const_iterator 哨兵；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
