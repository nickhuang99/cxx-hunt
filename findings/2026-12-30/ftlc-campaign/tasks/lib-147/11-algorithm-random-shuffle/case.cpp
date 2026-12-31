#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  std::random_shuffle(v.begin(), v.end());
  int s = 0; for (int x : v) s += x;
  std::printf("sum=%d size=%d\n", s, (int)v.size());
}
