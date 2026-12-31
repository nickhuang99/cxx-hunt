#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v;
  auto it = std::back_inserter(v);
  it = 1; it = 2; it = 3;
  std::printf("%zu %d %d\n", v.size(), v.front(), v.back());
  return 0;
}
