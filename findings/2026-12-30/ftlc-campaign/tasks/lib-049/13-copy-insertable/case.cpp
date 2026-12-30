// C++ named requirement: CopyInsertable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/CopyInsertable.html
#include <vector>
#include <cstdio>
struct C { int v; C(int x):v(x){} C(const C& o):v(o.v+1){} };
int main(){ std::vector<C> v; C c(1); v.push_back(c); printf("%d\n", v[0].v); return 0; }
