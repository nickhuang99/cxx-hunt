#include <cstdlib>
#include <iostream>
void handler() { std::cout << "quick-handler" << std::endl; }
int main() {
  std::at_quick_exit(handler);
  std::quick_exit(0);
  return 1;
}
