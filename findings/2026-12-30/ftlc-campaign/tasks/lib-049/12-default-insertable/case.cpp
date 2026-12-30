// C++ named requirement: DefaultInsertable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/DefaultInsertable.html
#include <vector>
#include <cstdio>
struct D { int v = 7; };
int main(){ std::vector<D> v; v.resize(2); printf("%zu %d\n", v.size(), v[1].v); return 0; }
