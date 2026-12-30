# invoke_r — 判定: 支持

**特性**：P2136R3「invoke_r」（C++23）
**为什么引入**：std::invoke_r<R>(f, args...) 在 invoke 之上强制要求返回可转换为 R（并以 R 返回），是 std::invoke 的返回类型安全版；cppreference `cpp/utility/functional/invoke`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 普通函数 `invoke_r<int>`/`invoke_r<long>`/`invoke_r<double>` 转换；成员函数指针调用 `invoke_r<int>(&S::m, s, 21)` 与 `(&s, 4)`；lambda；`noexcept` 透传 `static_assert`。

**三方**：cc 全 0、run_rc 全 0、md5 9481c7f5c3353236dd36e3e29d8e477b 相同（`2 42 8 3.0 7|`）。FTM `__cpp_lib_invoke_r 202106L` 三方相同。

**判定：支持**
