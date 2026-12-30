#include <system_error>
#include <cstdio>
int main(){
  auto r = std::generic_category() <=> std::generic_category();
  auto r2 = std::generic_category() <=> std::system_category();
  printf("%d %d %d\n", (int)(r == std::strong_ordering::equal), (int)(r2 == std::strong_ordering::equal), (int)(r2 != std::strong_ordering::equal)); }
