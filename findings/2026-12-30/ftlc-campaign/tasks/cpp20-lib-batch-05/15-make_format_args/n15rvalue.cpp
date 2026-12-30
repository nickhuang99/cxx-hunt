// ill-formed probe: in C++20 make_format_args takes Args&... (lvalue references only)
#include <format>
#include <cstdio>
int main() { auto a = std::make_format_args(42); (void)a; return 0; }
