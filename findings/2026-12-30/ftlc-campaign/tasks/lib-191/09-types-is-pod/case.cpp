#include <type_traits>
#include <iostream>
struct P { int x; char y; };
union U { int a; double b; };
int main() {
  std::cout << std::is_pod<P>::value << std::is_pod<U>::value << "\n";
  return (std::is_pod<P>::value && std::is_pod<U>::value) ? 0 : 1;
}
