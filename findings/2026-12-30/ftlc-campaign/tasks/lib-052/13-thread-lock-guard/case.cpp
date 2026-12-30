#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  { std::lock_guard<std::mutex> g(m, std::adopt_lock); }
  std::unique_lock<std::mutex> u(m, std::defer_lock);
  bool d = u.owns_lock();
  u.lock();
  std::cout << d << " " << u.owns_lock() << "\n";
  return (!d && u.owns_lock()) ? 0 : 1;
}
