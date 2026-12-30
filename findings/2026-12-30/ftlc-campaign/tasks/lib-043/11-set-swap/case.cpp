// set::swap (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/swap.html
#include <set>
#include <cstdio>
int main(){ std::set<int> a{1,2}, b{3,4,5}; a.swap(b); printf("%zu %d\n", a.size(), *a.begin()); return 0; }
