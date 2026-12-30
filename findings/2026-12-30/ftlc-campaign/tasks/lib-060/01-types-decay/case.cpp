#include <type_traits>
#include <iostream>
struct D : std::decay<int> { static_assert(std::is_same<std::decay<int&>::type, int>::value, "a"); };
int main() {
  bool a = std::is_same<std::decay<int[3]>::type, int*>::value;
  bool b = std::is_same<std::decay<const int&>::type, int>::value;
  bool c = std::is_same<std::decay<int(*)(int)>::type, int(*)(int)>::value;
  bool d = std::is_same<std::decay<int>::type, int>::value;
  std::cout << a << b << c << d << "\n";
  return (a && b && c && d) ? 0 : 1;
}
