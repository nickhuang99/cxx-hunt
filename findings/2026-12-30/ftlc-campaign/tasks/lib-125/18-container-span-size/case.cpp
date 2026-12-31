#include <span>
#include <cstdio>
int main(){
  int arr[4] = {1,2,3,4};
  std::span<int> s(arr);
  std::span<int, 2> f(arr, 2);
  std::printf("%zu %zu %d\n", s.size(), f.size(), (int)s.empty());
  return 0;
}
