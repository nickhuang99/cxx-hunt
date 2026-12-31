#include <type_traits>
#include <iostream>
template <class T> struct is_ptr : std::integral_constant<bool, false> {};
template <class T> struct is_ptr<T*> : std::integral_constant<bool, true> {};
int main() {
  std::cout << is_ptr<int>::value << is_ptr<int*>::value << "\n";
  return (!is_ptr<int>::value && is_ptr<int*>::value) ? 0 : 1;
}
