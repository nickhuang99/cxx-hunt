// C++ named requirement: EmplaceConstructible (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/EmplaceConstructible.html
#include <vector>
#include <cstdio>
struct E { int a, b; E(int x, int y):a(x),b(y){} };
int main(){ std::vector<E> v; v.emplace_back(2, 3); printf("%d %d\n", v[0].a, v[0].b); return 0; }
