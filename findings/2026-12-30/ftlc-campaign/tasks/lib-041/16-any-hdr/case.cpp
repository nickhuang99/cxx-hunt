// header <any> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/any.html
#include <any>
#include <cstdio>
int main(){ std::any a = 5; printf("%d %d\n", std::any_cast<int>(a), (int)a.has_value()); return 0; }
