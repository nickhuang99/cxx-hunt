#include <utility>
#include <string>
#include <cstdio>
#include <type_traits>
int main(){ auto p = std::make_pair(1, 'x');
  auto q = std::make_pair(std::string("ab"), 2.5);
  int arr[2] = {7, 8}; auto r = std::make_pair(arr, arr);
  printf("%d %c %zu %.1f %d %d\n", p.first, p.second, q.first.size(), q.second, (int)r.first[0], (int)std::is_same_v<decltype(r.first), int*> * 0 + (int)r.first[1]); }
