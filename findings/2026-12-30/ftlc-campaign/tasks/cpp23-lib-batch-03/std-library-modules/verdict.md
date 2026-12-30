# std-library-modules — 判定: 支持

**特性**：P2465R3 | import std; / import std.compat;。**paper**：P2465R3。
**为什么引入 / 规范**：read: cppreference cpp/language/modules + cpp/header; why: make the standard library a module (import std;). ftlc: import std; cc=0 rc=0 sum=6 (documented in ftlc docs/differences.md line 38: only import std; and std.compat;), also `import <vector>;` / `import std.io;` rejected by ftlc ("FTLC does not support C++ modules other than `import std;`", expected). gcc 16.2.0 needs -fmodules-ts AND prebuilt gcm.cache/std.gcm (we built from bits/std.cc, then cc=0 run=0 sum=6); plain gcc rejects 'import does not name a type'; clang 23.1.7: `module 'std' not found` (no std module built). Note ftlc accepts `import std;` under -std=c++11/17/20 too (docs: every -std<c++26 compiles C++23). __cpp_lib_modules: ftlc/gcc UNDEF, clang 202207L (known #701 class).

**case.cpp**：std-library-modules/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 1 |  |  |
| clang 23.1.7 | 1 |  |  |
| ftlc 0.5.5 | 0 | 0 | 6e34e71044592bcd5ca32480890c9393 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
