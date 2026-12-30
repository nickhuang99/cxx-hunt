#include <memory>
#include <iostream>
int main() {
  char buf[8] = {0};
  std::declare_no_pointers(buf, sizeof(buf));
  std::undeclare_no_pointers(buf, sizeof(buf));
  std::cout << sizeof(buf) << "\n";
  return 0;
}
