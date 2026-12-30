#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1,1,2}, b{3}; std::swap(a,b);
  std::printf("a=%zu a3=%zu b=%zu b1=%zu\n", a.size(), a.count(3), b.size(), b.count(1)); }
