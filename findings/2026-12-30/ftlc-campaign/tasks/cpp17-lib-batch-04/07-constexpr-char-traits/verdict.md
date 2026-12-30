# 07-constexpr-char-traits

## 判定

**支持**

## 为什么引入（why）

P0426R1 使 std::char_traits 的只读成员函数（length/compare/find/eq/lt/to_int_type/to_char_type/eq_int_type）在 C++17 为 constexpr，动机是让 constexpr 字符串处理可在编译期比较。

## 文档（本地 cppreference 镜像）

cppreference: string/char_traits.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: length/compare/find(空返回 nullptr)/eq/lt/to_int_type/to_char_type/eq_int_type 对 char/wchar_t/char16_t/char32_t 全在 static_assert 编译期成立；constexpr 函数内 find 定位 s+1。三方 md5 4d28dd84b2e188c89f52e4ff925687d3 一致 rv=0。注意 copy/move/assign 是 C++20 才 constexpr（gcc16 头为 _GLIBCXX20_CONSTEXPR），不属 P0426R1，已剔除。FTM: __cpp_lib_constexpr_char_traits gcc/clang=201611L ftlc 未定义（known #701 类）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
