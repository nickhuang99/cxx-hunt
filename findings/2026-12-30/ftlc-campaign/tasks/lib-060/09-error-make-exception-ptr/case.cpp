#include <exception>
#include <iostream>
int main() {
  std::exception_ptr e = std::make_exception_ptr(42);
  try { std::rethrow_exception(e); }
  catch (int v) { std::cout << v << "\n"; return v == 42 ? 0 : 1; }
  return 1;
}
