// header/optional — <optional> is C++17 (P0220); std::optional is not available under -std=c++11
#include <optional>
#include <cstdio>
int main(){
  std::optional<int> o(3);
  std::printf("has=%d val=%d\n", (int)o.has_value(), o?*o:0);
  return 0;
}
