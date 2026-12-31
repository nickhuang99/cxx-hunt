#include <thread>
#include <iostream>
int main() {
  int x = 1;
  std::thread a([&] { x += 1; });
  std::thread b([&] { x += 2; });
  a.swap(b);
  a.join(); b.join();
  std::cout << x << "\n";
  return x == 4 ? 0 : 1;
}
