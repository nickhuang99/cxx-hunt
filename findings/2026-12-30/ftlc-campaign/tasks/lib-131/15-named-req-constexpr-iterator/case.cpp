#include <iterator>
#include <array>
#include <cstdio>
int main(){ static constexpr int a[] = {1,2,3};
  constexpr auto it = std::counted_iterator<const int*>{a, 3};
  std::printf("c=%ld v=%d\n", (long)it.count(), *it); }
