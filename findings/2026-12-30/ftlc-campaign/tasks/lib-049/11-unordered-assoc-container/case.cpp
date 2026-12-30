// C++ named requirement: UnorderedAssociativeContainer (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/UnorderedAssociativeContainer.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> m{{1,2},{3,4}}; m.erase(1); printf("%zu %d\n", m.size(), m.at(3)); return 0; }
