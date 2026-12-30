#include <memory>
#include <type_traits>
#include <cstdio>
int main(){
  std::default_delete<int> d;
  int* p = new int(7);
  d(p);
  std::default_delete<int[]> da;
  int* arr = new int[2]{3, 4};
  da(arr);
  std::unique_ptr<int, std::default_delete<int>> u(new int(5));
  printf("%d %d\n", *u, (int)std::is_empty_v<std::default_delete<int>>);
}
