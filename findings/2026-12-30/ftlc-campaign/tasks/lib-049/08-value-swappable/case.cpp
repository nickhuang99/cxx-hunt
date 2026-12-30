// C++ named requirement: ValueSwappable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/ValueSwappable.html
#include <vector>
#include <iterator>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::iter_swap(v.begin(), v.begin()+1); printf("%d %d\n", v[0], v[1]); return 0; }
