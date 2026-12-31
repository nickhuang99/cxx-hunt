#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator it{v.begin(), 3};
  std::printf("%d\n", it[2]);
  return 0;
}
