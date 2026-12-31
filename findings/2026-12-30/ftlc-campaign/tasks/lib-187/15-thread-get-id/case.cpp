#include <thread>
#include <iostream>
int main() {
  std::thread::id a = std::this_thread::get_id();
  std::thread::id b = std::this_thread::get_id();
  std::cout << (a == b) << " " << (std::thread::id() != a) << "\n";
  return (a == b && a != std::thread::id()) ? 0 : 1;
}
