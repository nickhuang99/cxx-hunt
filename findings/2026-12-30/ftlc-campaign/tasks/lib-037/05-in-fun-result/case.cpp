#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> arr{1,2,3}; auto r = std::ranges::for_each(arr, [](int&){});
  printf("%d\n", (int)std::is_same_v<decltype(r), std::ranges::in_fun_result<int*, std::array<int,3>::iterator>>); }
