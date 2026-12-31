#include <thread>
#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> x(0);
  std::thread a([&] { for (int i = 0; i < 1000; ++i) { ++x; std::this_thread::yield(); } });
  std::thread b([&] { for (int i = 0; i < 1000; ++i) { ++x; std::this_thread::yield(); } });
  a.join(); b.join();
  std::cout << x.load() << "\n";
  return x.load() == 2000 ? 0 : 1;
}
