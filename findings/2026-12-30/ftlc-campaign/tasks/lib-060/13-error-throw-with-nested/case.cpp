#include <exception>
#include <stdexcept>
#include <iostream>
int main() {
  try {
    try { throw std::runtime_error("inner"); }
    catch (...) { std::throw_with_nested(std::runtime_error("outer")); }
  } catch (const std::nested_exception& ne) {
    try { ne.rethrow_nested(); }
    catch (const std::runtime_error& in) { std::cout << in.what() << "\n"; return 0; }
  }
  return 1;
}
