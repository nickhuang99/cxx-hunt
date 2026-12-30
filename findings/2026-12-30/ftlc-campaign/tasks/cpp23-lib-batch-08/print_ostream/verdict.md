# print_ostream — 判定: 支持

**特性**：P2093R14「print_ostream」（C++23）
**为什么引入**：std::print(ostream&, ...) 重载把结果写入任意 ostream（C++23 P2093 新增），用于与既有流生态衔接；cppreference `cpp/io/basic_ostream/print`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 写 `ostringstream`（int/double/`{:.3f}`/string/转义 `{{}}`），`os.str()` 长度 26、内容 `os 5 0.333\nlit\nbraces {} `。

**三方**：cc 全 0、run_rc 全 0、md5 90edffc389f16d5352218171acfa812e 相同。

**判定：支持**
