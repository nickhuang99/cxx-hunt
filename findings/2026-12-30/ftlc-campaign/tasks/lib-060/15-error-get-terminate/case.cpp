#include <exception>
#include <iostream>
int main() {
  std::terminate_handler h = std::get_terminate();
  std::set_terminate(h);
  std::cout << (std::get_terminate() == h) << "\n";
  return std::get_terminate() == h ? 0 : 1;
}
