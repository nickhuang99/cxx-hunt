// header <string_view> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu %c\n", sv.size(), sv.back()); return 0; }
