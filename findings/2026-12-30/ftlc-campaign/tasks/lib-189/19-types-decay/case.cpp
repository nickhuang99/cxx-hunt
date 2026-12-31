#include <type_traits>
#include <iostream>
int main() {
  int arr[3];
  (void)arr;
  using D = std::decay<int[3]>::type;
  bool a = std::is_same<D, int*>::value;
  bool b = std::is_same<std::decay<const int&>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
