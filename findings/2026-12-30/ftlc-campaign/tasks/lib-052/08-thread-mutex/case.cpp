// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  int x = 0;
  { std::lock_guard<std::mutex> g(m); x = 1; }
  m.lock(); bool try0 = m.try_lock(); m.unlock();
  std::cout << x << " " << try0 << "\n";
  return (x == 1 && !try0) ? 0 : 1;
}
