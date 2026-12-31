#include <numeric>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  std::printf("%d\n", std::accumulate(v.begin(), v.end(), 0));
  return 0;
}
