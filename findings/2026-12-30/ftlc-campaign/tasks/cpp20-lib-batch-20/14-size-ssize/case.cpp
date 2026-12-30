#include <iterator>
#include <vector>
#include <array>
#include <iostream>
#include <string>
#include <type_traits>
int main(){
  int arr[7] = {};
  const char s[] = "hello";
  std::vector<int> v(5);
  std::array<int, 3> a{};
  std::cout << std::boolalpha;
  std::cout << "sz=" << std::size(arr) << "," << std::size(v) << "," << std::size(a) << "," << std::size(s) << "|";
  std::cout << "ssz=" << std::ssize(arr) << "," << std::ssize(v) << "," << std::ssize(a) << "," << std::ssize(s) << "|";
  // return types
  static_assert(std::is_same_v<decltype(std::size(arr)), std::size_t>);
  static_assert(std::is_same_v<decltype(std::ssize(arr)), std::ptrdiff_t>);
  static_assert(std::is_same_v<decltype(std::ssize(v)), std::ptrdiff_t>);
  static_assert(std::is_same_v<decltype(std::ssize(s)), std::ptrdiff_t>);
  static_assert(noexcept(std::size(arr)) && noexcept(std::ssize(arr)));
  std::cout << "types=" << 1 << "|";
  // boundary: negative signedness (ssize is signed)
  std::cout << "signed=" << (std::ssize(arr) - 10 < 0) << "|";
  // boundary: constexpr on array
  static constexpr int ca[4] = {1, 2, 3, 4};
  static_assert(std::size(ca) == 4 && std::ssize(ca) == 4);
  std::cout << "cxp=" << std::size(ca) << "|";
  std::cout << "\n";
}
