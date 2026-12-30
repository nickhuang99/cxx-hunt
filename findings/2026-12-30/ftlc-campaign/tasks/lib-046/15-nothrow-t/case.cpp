// std::nothrow_t (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/nothrow_t.html
#include <new>
#include <cstdio>
int main(){ std::nothrow_t t; (void)t; int* p = new (std::nothrow) int(3); printf("%d\n", *p); delete p; return 0; }
