#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto r = std::partition(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
  std::printf("even=%d\n", (int)(r - v.begin()));
}
