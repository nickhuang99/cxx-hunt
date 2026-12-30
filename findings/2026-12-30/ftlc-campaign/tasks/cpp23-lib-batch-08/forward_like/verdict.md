# forward_like — 判定: 支持

**特性**：P2445R1「forward_like」（C++23）
**为什么引入**：std::forward_like<Owner>(x) 以宿主对象的值类别+cv 转发成员/子对象，解决「把成员传给另一个函数时保持宿主限定」的问题；cppreference `cpp/utility/forward_like`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 5 条 `static_assert` 覆盖 `Box&`→`Box&`、`const Box&`→`const Box&`、`Box`→`Box&&`、`Box&&`→`Box&&`、`const Box`→`const Box&&`；再以 `fwd_like(std::move(b), b.s)` 移动成员，运行输出 `box!||`。

**三方**：cc 全 0、run_rc 全 0、md5 d827d11f597418bf6cdafc6f3e43f3f3 相同。FTM `__cpp_lib_forward_like 202207L` 三方相同。

**判定：支持**
