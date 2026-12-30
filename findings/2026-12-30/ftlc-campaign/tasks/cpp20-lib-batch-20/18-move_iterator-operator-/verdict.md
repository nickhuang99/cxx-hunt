# 18-move_iterator-operator- — operator-(move_iterator, move_sentinel) — `-std=c++20 -O0`

**判定：支持**

- **feature**：operator-(move_iterator, move_sentinel)（C++20 行）
- **page**：cppreference `cpp/iterator/move_iterator/operator-2`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/move_iterator/operator-2.html）；规范/提案：P0896R4 C++20
- **为什么引入**：计算 move_iterator 与 move_sentinel 的距离，sized_sentinel_for 支持。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 18-move_iterator-operator--case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=62884e99be3421bb6469e8e4288cafac out=fwd=0,-4|rev=0,4|mid=-2|type=1|mm=4|sized=1|~
   gcc   run_rc=0 md5=62884e99be3421bb6469e8e4288cafac out=fwd=0,-4|rev=0,4|mid=-2|type=1|mm=4|sized=1|~
   clang run_rc=0 md5=62884e99be3421bb6469e8e4288cafac out=fwd=0,-4|rev=0,4|mid=-2|type=1|mm=4|sized=1|~
```
- **依据/备注**：case.cpp 测正向/反向减法、mid、move_iterator - move_iterator、sized_sentinel_for static_assert；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
