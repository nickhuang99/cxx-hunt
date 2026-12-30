// header/flat set — <flat_set> is C++23 (P1222); under -std=c++11 it must not be usable
#include <flat_set>
#include <cstdio>
int main(){
  std::flat_set<int> s;
  std::printf("sz=%zu\n", s.size());
  return 0;
}
