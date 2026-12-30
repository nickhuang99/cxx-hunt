// operator== for std::from_chars_result is C++20 (cppreference from_chars_result "since C++20")
#include <charconv>
int main(){ const char* p = "1"; std::from_chars_result a{p, std::errc{}}; return a == a; }
