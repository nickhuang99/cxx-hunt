# move_only_function — 判定: 支持

**特性**：P0288R9「move_only_function」（C++23）
**为什么引入**：move_only_function 是可移动、不可拷贝的类型擦除可调用对象包装器（可承载 unique_ptr 捕获），解决 std::function 要求可拷贝的限制；cppreference `cpp/utility/functional/move_only_function`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 捕获 `unique_ptr` 的 lambda 构造 → 移动 → 调用；`static_assert` 校验不可拷贝/可移动；`vector` 存放；`= nullptr` 置空。

**三方**：cc 全 0、run_rc 全 0、md5 34f144966611b8fcbb2355b203388e3d 相同（`8 7 1|`）。FTM `__cpp_lib_move_only_function 202110L` 三方相同。

**判定：支持**
