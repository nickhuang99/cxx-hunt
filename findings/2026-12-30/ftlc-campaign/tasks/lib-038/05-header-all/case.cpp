#include <vector>
#include <map>
#include <algorithm>
#include <numeric>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  int s = std::accumulate(v.begin(), v.end(), 0);
  printf("%d %d\n", s, (int)(std::sort(v.begin(), v.end()), v.front())); }
