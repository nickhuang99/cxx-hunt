#include <thread>
#include <functional>
#include <iostream>
int main() {
  std::hash<std::thread::id> h;
  std::thread::id id = std::this_thread::get_id();
  std::size_t a = h(id);
  std::size_t b = h(id);
  std::cout << (a == b) << "\n";
  return a == b ? 0 : 1;
}
