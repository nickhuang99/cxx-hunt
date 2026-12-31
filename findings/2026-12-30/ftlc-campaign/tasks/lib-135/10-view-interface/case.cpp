#include <ranges>
#include <cstdio>
struct V : std::ranges::view_interface<V> {
  int d[3] = {1,2,3};
  int* begin() { return d; }
  int* end() { return d + 3; }
};
int main(){
  V v;
  std::printf("bool=%d empty=%d front=%d size=%d\n", (int)(bool)v, (int)v.empty(), v.front(), (int)v.size());
}
