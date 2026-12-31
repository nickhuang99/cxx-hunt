#include <cstdlib>
#include <iostream>
void bye2() { std::cout << "exit-handler" << std::endl; }
int main() {
  std::atexit(bye2);
  std::cout << "before" << std::endl;
  std::exit(0);
  return 1;
}
