#include <forward_list>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  int arr[]{10,20,30};
  std::forward_list<int> fl;
  fl.prepend_range(std::ranges::subrange(arr, arr+3));
  fl.prepend_range(std::views::iota(1,4));
  fl.prepend_range(std::vector<int>{7});
  for (int x : fl) std::printf("%d ", x);
  std::printf("\n");
}
