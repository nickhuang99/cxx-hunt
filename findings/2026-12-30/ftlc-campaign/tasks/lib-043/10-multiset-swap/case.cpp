// multiset::swap (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/swap.html
#include <set>
#include <cstdio>
int main(){ std::multiset<int> a{1,2,2}, b{3}; a.swap(b); printf("%zu %d\n", a.size(), *a.begin()); return 0; }
