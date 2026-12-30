// header <utility> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/utility.html
#include <utility>
#include <cstdio>
int main(){ std::pair<int,int> p{1,2}; std::swap(p.first, p.second); printf("%d %d\n", p.first, p.second); return 0; }
