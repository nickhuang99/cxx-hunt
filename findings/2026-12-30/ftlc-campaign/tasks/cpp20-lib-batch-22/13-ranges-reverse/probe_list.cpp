// probe_list: ranges::reverse on a bidirectional non-contiguous range (std::list)
#include <algorithm>
#include <cstdio>
#include <list>
int main() {
  std::list<int> l{1, 2, 3, 4};
  std::ranges::reverse(l);
  for (int x : l) std::printf("%d ", x);
  std::printf("\n");
  return 0;
}
