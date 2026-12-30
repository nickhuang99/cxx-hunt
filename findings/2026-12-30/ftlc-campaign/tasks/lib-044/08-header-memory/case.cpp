// header <memory> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int[]> p(new int[2]{1,2}); printf("%d\n", p[1]); return 0; }
