// N4267: u8 character literals (C++17)
// [lex.ccon]: encoding-prefix u8 ' c-char ' ; value is a single char, type char (C++17; char8_t in C++20)
// cppreference: language/character_literal.html  (2) u8'c-char' (since C++17)
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(u8'a'), char>::value, "u8 char literal has type char in C++17");
static_assert(u8'a' == 'a', "value");
static_assert(u8'\n' == 10, "escape");
static_assert(u8'~' == 126, "tilde");
static_assert(sizeof(u8'A') == 1, "size 1");
int main(){ char c = u8'Z'; std::printf("%c %d %zu\n", c, (int)u8'\x7f', sizeof(u8'A')); return c == 'Z' ? 0 : 1; }
