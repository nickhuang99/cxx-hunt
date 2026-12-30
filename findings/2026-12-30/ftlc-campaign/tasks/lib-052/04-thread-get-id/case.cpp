#include <thread>
#include <iostream>
int main() {
  auto id = std::this_thread::get_id();
  bool ok = id != std::thread::id();
  std::cout << ok << " " << (std::hash<std::thread::id>()(id) == std::hash<std::thread::id>()(id)) << "\n";
  return ok ? 0 : 1;
}
