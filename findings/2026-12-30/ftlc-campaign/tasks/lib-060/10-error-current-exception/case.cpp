#include <exception>
#include <iostream>
int main() {
  std::exception_ptr none = std::current_exception();
  try { throw 7; }
  catch (...) {
    std::exception_ptr e = std::current_exception();
    std::cout << (none == nullptr) << " " << (bool)e << "\n";
    return (none == nullptr && e) ? 0 : 1;
  }
  return 1;
}
