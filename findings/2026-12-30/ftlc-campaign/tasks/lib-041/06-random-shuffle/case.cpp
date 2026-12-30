// std::shuffle (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/random_shuffle.html
#include <algorithm>
#include <vector>
#include <random>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5,6,7,8,9}, w = v;
  std::mt19937 g1(12345), g2(12345);
  std::shuffle(v.begin(), v.end(), g1); std::shuffle(w.begin(), w.end(), g2);
  std::vector<int> sorted = v; std::sort(sorted.begin(), sorted.end());
  bool perm = true; for (int i=0;i<10;i++) perm &= sorted[i]==i;
  printf("%d %d\n", (int)perm, (int)(v==w)); return 0; }
