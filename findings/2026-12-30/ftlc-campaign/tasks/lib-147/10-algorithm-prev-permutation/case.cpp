#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  bool ok = std::prev_permutation(v.begin(), v.end());
  std::printf("ok=%d %d%d%d\n", (int)ok, v[0], v[1], v[2]);
}
