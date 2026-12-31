#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; std::mt19937 g(42);
  std::shuffle(v.begin(), v.end(), g);
  int s = 0; for (int x : v) s = s*10 + x;
  std::printf("%d %d\n", s, (int)(v.size()==5)); }
