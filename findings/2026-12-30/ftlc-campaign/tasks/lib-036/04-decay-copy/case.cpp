#include <type_traits>
#include <cstdio>
#include <utility>
#include <ranges>
int main(){
  int arr[3] = {1,2,3};
  std::decay_t<decltype(arr)> c{};
  int x = 5;
  std::ranges::single_view<int> v(x);
  printf("%d %d %d\n", (int)std::is_same_v<std::decay_t<int&>, int>, (int)(c[0] == 0), (int)*v.begin()); }
