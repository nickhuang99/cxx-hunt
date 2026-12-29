# p2513r4-char8-array-init — 判定: 支持

**特性**：P2513R4「char8_t Compatibility and Portability Fix」（DR20，C++23）。**为什么引入**：C++20 引入 `char8_t` 后，`char a[] = u8"abc";`（C++17 合法、C 也合法）变非法，破坏兼容性；P2513R4 允许 UTF-8 字符串字面量初始化 `char` 或 `unsigned char` 数组（不能是 `signed char`），FTM `__cpp_char8_t 202207L`（cppreference `language/aggregate_initialization.html` DR 表：`P2513R4 C++20 a UTF-8 string literal could not initialize an array of char or unsigned char ... → such initialization is valid`；`feature_test.html` `__cpp_char8_t ... 202207L P2513R4`）。
**正例 case.cpp**（`char a[]=u8"abc"; unsigned char b[]=u8"xyz"; char c[6]=u8"hi"; char8_t d[]=u8"q";`）：三方 cc=0，输出相同 `a=4 cmp=0 tail=0 b=4 b2=122 c=6 c5=0 d=2`（md5 6d5a0ef806f36d6bb2d5b72a7aec13d6）。FTM `__cpp_char8_t`：ftlc/gcc/clang 均 202207L。
**负例**：neg_too_long.cpp（`char a[2]=u8"abc"`）三方 cc=1；ext_signed_char.cpp（`signed char a[]=u8"abc"`）三方 cc=1。
**判定：支持**。
