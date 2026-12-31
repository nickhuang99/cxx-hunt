#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; int x=5;
  std::printf("%d\n", (int)std::same_as<decltype(std::ranges::iter_move(std::basic_const_iterator<int*>(a))), const int&&>); }
