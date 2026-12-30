// std::hardware_destructive_interference_size (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/hardware_destructive_interference_size.html
#include <new>
#include <cstdio>
int main(){ printf("%d\n", (int)(std::hardware_destructive_interference_size >= 1)); return 0; }
