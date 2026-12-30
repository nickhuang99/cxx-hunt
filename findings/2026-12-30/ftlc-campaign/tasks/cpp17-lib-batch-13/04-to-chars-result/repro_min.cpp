// operator== for std::to_chars_result is C++20 (cppreference to_chars_result "since C++20")
#include <charconv>
int main(){ char b[8]; auto r = std::to_chars(b, b+8, 1); return r == r; }
