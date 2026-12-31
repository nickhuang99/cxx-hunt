#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5}, o(5);
  std::rotate_copy(v.begin(), v.begin() + 2, v.end(), o.begin());
  std::printf("%d%d%d%d%d\n", o[0], o[1], o[2], o[3], o[4]);
}
