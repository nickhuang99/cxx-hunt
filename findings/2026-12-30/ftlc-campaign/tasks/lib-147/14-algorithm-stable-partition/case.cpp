#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  std::stable_partition(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
  std::printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]);
}
