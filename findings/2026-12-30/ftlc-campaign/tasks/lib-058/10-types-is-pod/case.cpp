#include <type_traits>
#include <iostream>
struct POD { int a; double b; };
struct NP { int a; NP() {} };
int main() {
  std::cout << std::is_pod<POD>::value << std::is_pod<NP>::value << "\n";
  return (std::is_pod<POD>::value && !std::is_pod<NP>::value) ? 0 : 1;
}
