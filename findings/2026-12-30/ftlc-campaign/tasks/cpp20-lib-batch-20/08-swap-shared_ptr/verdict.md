# 08-swap-shared_ptr — std::swap(std::shared_ptr) — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::swap(std::shared_ptr)（C++20 行）
- **page**：cppreference `cpp/memory/shared_ptr/swap2`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/swap2.html）；规范/提案：C++11 起
- **为什么引入**：shared_ptr 的 std::swap 特化，常数时间交换控制块指针。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 08-swap-shared_ptr-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=b9438dbdacff2db1834c66282ecb0b32 out=adl=200,100|std=100,200|empty=1,1|back=100,1|cnt=2,2|same=1|noex=1|~
   gcc   run_rc=0 md5=b9438dbdacff2db1834c66282ecb0b32 out=adl=200,100|std=100,200|empty=1,1|back=100,1|cnt=2,2|same=1|noex=1|~
   clang run_rc=0 md5=b9438dbdacff2db1834c66282ecb0b32 out=adl=200,100|std=100,200|empty=1,1|back=100,1|cnt=2,2|same=1|noex=1|~
```
- **依据/备注**：case.cpp 测 ADL swap、std::swap、空指针交换、use_count 保持、noexcept；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
