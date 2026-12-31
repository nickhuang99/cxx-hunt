#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v;
  v.push_back(1); v.emplace_back(2);
  v.resize(4, 9);
  std::printf("%zu %d %d %d\n", v.size(), v[0], v[2], v.capacity() >= 4 ? 1 : 0);
  return 0;
}
