#include <functional>
#include <iostream>
int f(int x); 
int main() {
  // is_bind_expression / is_placeholder on plain function and std::bind result
  bool a = std::is_bind_expression<decltype(std::bind(f, 1))>::value;
  bool b = std::is_bind_expression<int>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
int f(int x) { return x; }
