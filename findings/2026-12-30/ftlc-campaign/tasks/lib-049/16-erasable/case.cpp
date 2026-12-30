// C++ named requirement: Erasable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/Erasable.html
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; v.erase(v.begin()+1); printf("%zu %d\n", v.size(), v[1]); return 0; }
