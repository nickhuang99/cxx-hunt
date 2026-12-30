#include <cstdalign>
#include <iostream>
struct alignas(8) S { int x; };
int main() {
  S s{1};
  std::cout << alignof(S) << " " << s.x << "\n";
  return (alignof(S) == 8 && s.x == 1) ? 0 : 1;
}
