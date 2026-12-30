// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <atomic>
#include <iostream>
int main() {
  std::once_flag f;
  std::atomic<int> n(0);
  auto f1 = [&]{ std::call_once(f, [&]{ n.fetch_add(1); }); };
  std::thread a(f1), b(f1);
  a.join(); b.join();
  std::cout << n.load() << "\n";
  return n.load() == 1 ? 0 : 1;
}
