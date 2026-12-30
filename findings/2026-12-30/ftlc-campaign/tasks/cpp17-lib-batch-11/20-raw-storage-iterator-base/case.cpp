#include <memory>
#include <cstdio>
int main(){
  // std::raw_storage_iterator (deprecated in C++17, removed in C++20): base() returns the
  // underlying output iterator ([raw.storage.iterator] / cppreference raw_storage_iterator::base).
  int buf[2] = {-1, -1};
  std::raw_storage_iterator<int*, int> it(buf);
  printf("base_before=%d\n", (int)(it.base() == buf));
  *it = 5;
  ++it;
  *it = 6;
  printf("base_after=%d vals=%d %d\n", (int)(it.base() == buf + 1), buf[0], buf[1]);
  return 0;
}
