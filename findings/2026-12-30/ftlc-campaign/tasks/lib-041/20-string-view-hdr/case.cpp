// header <string_view> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("hello"); printf("%d %c\n", (int)sv.size(), sv[1]); return 0; }
