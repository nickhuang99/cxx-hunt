#include <type_traits>
#include <iostream>
struct Tr { int x; };
struct NTr { NTr() {} int x; };
int main() {
  std::cout << std::is_trivial<Tr>::value << std::is_trivial<NTr>::value << "\n";
  return (std::is_trivial<Tr>::value && !std::is_trivial<NTr>::value) ? 0 : 1;
}
