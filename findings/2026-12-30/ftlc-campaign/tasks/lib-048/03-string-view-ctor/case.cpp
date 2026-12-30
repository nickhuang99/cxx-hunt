// std::basic_string_view::basic_string_view (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu\n", sv.size()); return 0; }
