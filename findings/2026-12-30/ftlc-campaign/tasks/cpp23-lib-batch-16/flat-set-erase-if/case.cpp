#include <flat_set>
#include <cstdio>
int main(){
  std::flat_set<int> s{1,2,3,4,5,6};
  auto n = std::erase_if(s, [](int x){ return x%2==0; });
  std::printf("n=%zu:", n);
  for (int x : s) std::printf(" %d", x);
  std::printf(" sz=%zu\n", s.size());
  auto m = std::erase_if(s, [](const int& x){ return x < 0; });
  std::printf("m=%zu\n", m);
}
