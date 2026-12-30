#include <tuple>
#include <string>
#include <iostream>
int main() {
  std::tuple<int, std::string, double> t(1, "ab", 2.5);
  int a; std::string s; double d;
  std::tie(a, s, d) = t;
  std::cout << a << s << d << " " << std::tuple_size<decltype(t)>::value << "\n";
  return (a == 1 && s == "ab" && d == 2.5 && std::tuple_size<decltype(t)>::value == 3) ? 0 : 1;
}
