#include <iterator>
#include <cstdio>
int main(){ using S = std::const_sentinel<int*>;
  std::printf("%d %d\n", (int)std::is_same_v<S, std::basic_const_iterator<int*>>, (int)std::is_same_v<std::const_sentinel<int*>, int*>); }
