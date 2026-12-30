#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s{5,5,7};
  auto h = s.find(5); auto mis = s.find(6);
  std::printf("hit=%d val=%d miss=%d cnt=%zu\n", h!=s.end(), h!=s.end()?*h:-1, mis==s.end(), s.count(5)); }
