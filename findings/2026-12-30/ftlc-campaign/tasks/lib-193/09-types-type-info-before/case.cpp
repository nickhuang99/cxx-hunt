#include <typeinfo>
#include <iostream>
struct A { virtual ~A() {} };
struct B : A {};
int main() {
  B b;
  A& a = b;
  const std::type_info& ta = typeid(a);
  const std::type_info& tb = typeid(b);
  std::cout << (ta == tb) << " " << (ta.name() != 0) << "\n";
  return ta == tb ? 0 : 1;
}
