#include <thread>
#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> x(0);
  std::thread t([&]{ x.fetch_add(1); });
  t.join();
  std::this_thread::yield();
  std::cout << x.load() << "\n";
  return x.load() == 1 ? 0 : 1;
}
