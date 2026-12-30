# to_underlying — 判定: 支持

**特性**：P1682R3「to_underlying」（C++23）
**为什么引入**：std::to_underlying(e) 把枚举转成其底层类型（不改变值），替代冗长的 static_cast<std::underlying_type_t<E>>；cppreference `cpp/utility/to_underlying`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `enum class E : signed char` 与 `enum class Wide : unsigned long long` — `static_assert` 校验返回类型（signed char / unsigned long long / unsigned int）、constexpr 求值 `to_underlying(E::neg) == -3`、运行输出 `-3 7 1099511627776 -3`。

**三方**：cc 全 0；run_rc 全 0；输出 md5 4f948c40d3a831f09f4306d022ff0a34 三方逐字节相同。
（三方都报 `-Wunused-result` nodiscard 警告，一致。）FTM: `__cpp_lib_to_underlying 202102L` 三方相同。

**判定：支持**
