#include <new>
#include <iostream>
int main() {
  std::bad_array_new_length e;
  std::bad_alloc* b = &e;
  std::cout << (b != nullptr) << " " << e.what() << "\n";
  return 0;
}
