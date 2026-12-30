#include <type_traits>
#include <iostream>
// named requirement PODType
struct P { int a; int b; };
static_assert(std::is_pod<P>::value, "POD");
int main() {
  P p{1, 2};
  std::cout << p.a + p.b << " " << std::is_pod<P>::value << "\n";
  return (p.a == 1 && std::is_pod<P>::value) ? 0 : 1;
}
