#include <forward_list>
#include <vector>
#include <cstdio>
int main(){
  std::forward_list<int> fl{3,4};
  fl.prepend_range(std::vector<int>{1,2});
  fl.prepend_range(std::initializer_list<int>{-1,0});
  std::forward_list<int> empty;
  fl.prepend_range(empty);
  for (int x : fl) std::printf("%d ", x);
  std::printf("| front=%d\n", fl.front());
}
