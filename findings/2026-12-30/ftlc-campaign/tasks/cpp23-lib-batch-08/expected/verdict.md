# expected — 判定: 支持

**特性**：P0323R12P2549R1「expected」（C++23）
**为什么引入**：std::expected<T,E> 以值类型表达「成功或错误」，替代异常/out-param；P2505 monadic ops 可在其上链式编排；cppreference `cpp/utility/expected`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `expected<int,string>` 成功/失败两路；`.and_then` / `.transform_error` 链式；`expected<void,int>`；`static_assert` 校验 `value()` 返回 `int&`；`.value()` 抛 `bad_expected_access<string>` 并打印 `threw:bad`。

**三方**：cc 全 0、run_rc 全 0、md5 d569f59f2d729058a9ebf3f812bd3cbd 相同（输出 `42 43 0 3 1|threw:bad`）。
FTM: `__cpp_lib_expected` ftlc 202202L vs gcc/clang 202211L → **known #701**（不重报）。

**判定：支持**
