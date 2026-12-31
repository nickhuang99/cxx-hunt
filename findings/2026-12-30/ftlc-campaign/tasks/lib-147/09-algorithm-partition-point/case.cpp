#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{2,4,6,1,3};
  auto it = std::partition_point(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
  std::printf("idx=%d val=%d\n", (int)(it - v.begin()), *it);
}
