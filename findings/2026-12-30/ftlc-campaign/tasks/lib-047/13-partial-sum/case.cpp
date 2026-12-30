// std::partial_sum (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/partial_sum.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, o(4); std::partial_sum(v.begin(), v.end(), o.begin());
  printf("%d %d %d\n", o[0], o[2], o[3]); return 0; }
