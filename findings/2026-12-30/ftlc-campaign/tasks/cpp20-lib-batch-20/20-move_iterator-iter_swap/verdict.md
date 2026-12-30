# 20-move_iterator-iter_swap — iter_swap(std::move_iterator) / ranges::iter_swap — `-std=c++20 -O0`

**判定：支持**

- **feature**：iter_swap(std::move_iterator) / ranges::iter_swap（C++20 行）
- **page**：cppreference `cpp/iterator/move_iterator/iter_swap`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/move_iterator/iter_swap.html）；规范/提案：P0896R4 C++20
- **为什么引入**：move_iterator 的隐藏友元 iter_swap，按移动语义交换两个底层迭代器指向的对象。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 20-move_iterator-iter_swap-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=76100976084558f3e5a3384f58d148ac out=mm=yx|un=1|mn=qp|mo=21|self=y|~
   gcc   run_rc=0 md5=76100976084558f3e5a3384f58d148ac out=mm=yx|un=1|mn=qp|mo=21|self=y|~
   clang run_rc=0 md5=76100976084558f3e5a3384f58d148ac out=mm=yx|un=1|mn=qp|mo=21|self=y|~
```
- **依据/备注**：case.cpp 测 move_iterator 互交换、与普通迭代器、raw pointer 上的 move_iterator、move-only unique_ptr、自身交换；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
