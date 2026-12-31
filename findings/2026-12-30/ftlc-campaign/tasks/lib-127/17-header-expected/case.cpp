#include <expected>
#include <cstdio>
int main(){
  std::expected<int, int> e = 5;
  std::printf("%d\n", e ? *e : -1);
  return 0;
}
