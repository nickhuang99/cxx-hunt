#include <exception>
#include <stdexcept>
#include <iostream>
int main() {
  int r = 0;
  try { std::rethrow_if_nested(std::runtime_error("plain")); r = 0; }
  catch (...) { r = 1; }
  std::cout << r << "\n";
  return r == 0 ? 0 : 1;
}
