#include <thread>
#include <iostream>
int main() {
  std::thread a;
  std::thread b([] { });
  a.swap(b);
  bool moved = a.joinable() && !b.joinable();
  a.join();
  std::cout << moved << "\n";
  return moved ? 0 : 1;
}
