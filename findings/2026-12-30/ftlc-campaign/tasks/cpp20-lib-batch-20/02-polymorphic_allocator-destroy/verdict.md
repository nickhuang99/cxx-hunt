# 02-polymorphic_allocator-destroy — std::pmr::polymorphic_allocator<T>::destroy — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::pmr::polymorphic_allocator<T>::destroy（C++20 行）
- **page**：cppreference `cpp/memory/polymorphic_allocator/destroy`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/polymorphic_allocator/destroy.html）；规范/提案：LWG 3036 (deprecated in C++20) / P2875R4 (undeprecated in C++26)
- **为什么引入**：destroy(U*) 与 allocator_traits::destroy 统一：C++20 将其标为 deprecated（LWG 3036），直到 C++26 才 undeprecated。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 02-polymorphic_allocator-destroy-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=60204d563516fcf43d7121ffe5aea4e4 out=live=1|dead=2|traits=2|upt=2|~
   gcc   run_rc=0 md5=60204d563516fcf43d7121ffe5aea4e4 out=live=1|dead=2|traits=2|upt=2|~
   clang run_rc=0 md5=60204d563516fcf43d7121ffe5aea4e4 out=live=1|dead=2|traits=2|upt=2|~
```
- **依据/备注**：case.cpp 测 new_object + destroy、allocator_traits::destroy 路径、异构 allocator 的 destroy；三方 cc=0 run=0 一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
