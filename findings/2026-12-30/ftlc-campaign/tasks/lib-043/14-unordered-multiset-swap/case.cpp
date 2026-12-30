// unordered_multiset::swap (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/swap.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1,1,2}, b{3}; a.swap(b); printf("%zu %d\n", a.size(), *a.begin()); return 0; }
