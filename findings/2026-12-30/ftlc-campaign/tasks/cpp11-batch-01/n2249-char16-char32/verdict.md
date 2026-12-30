# N2249 — char16_t and char32_t（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `4a991a025b9c`，输出 `65 1F600 2 2 12 8 E9 E9`）。

## 为什么引入（[why]）
C++98 无可移植 UTF-16/UTF-32 字符类型；C++11 加入 `char16_t`/`char32_t` 及 `u'…'`/`U'…'`/`u"…"`/`U"…"` 字面量和 `std::u16string`/`std::u32string`（[lex.ccon]/[lex.string]）。

## 用例
- `case.cpp`：`char16_t c=u'A'`、`char32_t d=U'\U0001F600'`、`u"h\u00e9"`、`U"\u00e9"`、`std::u16string`/`std::u32string`，`static_assert(sizeof(char16_t)==2)`、`sizeof(char32_t)==4`、`sizeof(u"A")==4`、`sizeof(U"A")==8`。
- 外围探针（`u'Z'` 作模板实参、decltype 类型）三方一致。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 4a991a025b9c。

## FTM（known #701，不重复报）
`__cpp_unicode_characters`：ftlc 201411L vs gcc 200704L。u8 字符串/字符语义（N4267/char8_t）不属 N2249，不在本 feature 判 DIFF。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.ccon.html`、`lex.string.html`；cppreference `11.html` N2249（gcc 4.4 / clang 2.9）。
