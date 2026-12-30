# 06-get_deleter — std::get_deleter — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::get_deleter（C++20 行）
- **page**：cppreference `cpp/memory/shared_ptr/get_deleter`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/get_deleter.html）；规范/提案：C++11 起
- **为什么引入**：取回 shared_ptr 持有的 deleter 指针，无 deleter 时返回 nullptr。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 06-get_deleter-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=f3fa49be3cbd928f93386530e0feb536 out=got=1,42|wrong=0|fn=1,1|mk=1|const=1|noex=1|alias=1|copy=7|~
   gcc   run_rc=0 md5=f3fa49be3cbd928f93386530e0feb536 out=got=1,42|wrong=0|fn=1,1|mk=1|const=1|noex=1|alias=1|copy=7|~
   clang run_rc=0 md5=f3fa49be3cbd928f93386530e0feb536 out=got=1,42|wrong=0|fn=1,1|mk=1|const=1|noex=1|alias=1|copy=7|~
```
- **依据/备注**：case.cpp 测自定义 deleter、错误类型返回 nullptr、函数指针 deleter、make_shared（无 deleter）、const 路径、noexcept、拷贝 deleter、aliasing；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
