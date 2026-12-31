#include <type_traits>
#include <iostream>
#include <new>
struct S { S() {} };
int main() {
  std::aligned_storage<sizeof(S), alignof(S)>::type buf;
  S* p = new (&buf) S();
  std::cout << (p != nullptr) << "\n";
  return p != nullptr ? 0 : 1;
}
