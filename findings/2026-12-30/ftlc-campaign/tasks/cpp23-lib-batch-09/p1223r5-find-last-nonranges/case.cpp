#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,2};
  auto it = std::find_last(v, 2);   // no such entity in namespace std (C++23)
  std::printf("found=%ld\n", (long)(it.begin()-v.begin()));
  return 0;
}
