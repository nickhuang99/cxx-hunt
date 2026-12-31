#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{5,3,8,1,9};
  std::vector<int> out(3);
  std::partial_sort_copy(v.begin(), v.end(), out.begin(), out.end());
  std::printf("%d %d %d\n", out[0], out[1], out[2]);
}
