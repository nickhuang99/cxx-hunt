#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  std::vector<int> a, b;
  std::partition_copy(v.begin(), v.end(), std::back_inserter(a), std::back_inserter(b),
                      [](int x){ return x % 2 == 0; });
  std::printf("a=%d b=%d\n", (int)a.size(), (int)b.size());
}
