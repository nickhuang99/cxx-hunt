#include <cstdlib>
#include <iostream>
void bye() { std::cout << "atexit" << std::endl; }
int main() {
  std::atexit(bye);
  std::cout << "main" << std::endl;
  return 0;
}
