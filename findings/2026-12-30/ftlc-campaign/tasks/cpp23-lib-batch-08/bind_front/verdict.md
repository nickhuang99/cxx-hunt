# bind_front — 判定: 支持

**特性**：P0356R5/P2387R3「bind_front」（C++23）
**为什么引入**：std::bind_front / std::bind_back 以成员指针与参数前置/后置绑定（优于 std::bind 的占位符方案）；cppreference `cpp/utility/functional/bind_front`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `bind_front(add3,1,2)(3)` == 123；`bind_back(add3,5,6)(1)` == 156；成员函数指针 `bind_front(&S::m, S{})(21)` == 42；`static_assert` 返回类型。

**三方**：cc 全 0、run_rc 全 0、md5 6a021bf907478f33d672e907c4e2ed9b 相同（`123 156 42|`）。
FTM `__cpp_lib_bind_front 201907L` 三方相同（bind_back 无独立 FTM）。

**判定：支持**
