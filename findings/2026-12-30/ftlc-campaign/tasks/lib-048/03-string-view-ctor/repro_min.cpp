// std::basic_string_view is C++17 ([string.view] / N3921) — not available in -std=c++14
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu\n", sv.size()); return 0; }
