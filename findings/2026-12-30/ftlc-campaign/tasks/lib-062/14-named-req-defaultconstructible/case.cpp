#include <iostream>
#include <vector>
// named requirement DefaultConstructible: T(), T{} are valid and build a value
struct S { int v; S() : v(7) {} };
int main() {
  S s;
  std::vector<int> v;
  std::cout << s.v << " " << v.size() << "\n";
  return (s.v == 7 && v.size() == 0) ? 0 : 1;
}
