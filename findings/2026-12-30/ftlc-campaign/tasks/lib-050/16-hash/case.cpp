// std::hash (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/hash.html
#include <functional>
#include <cstdio>
struct K { int v; };
namespace std { template<> struct hash<K> { size_t operator()(const K& k) const { return k.v * 7; } }; }
int main(){ printf("%d %d\n", (int)(std::hash<int>()(1) == std::hash<int>()(1)), (int)(std::hash<K>()(K{2}) == 14)); return 0; }
