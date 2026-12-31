#include <mutex>
#include <iostream>
int main() {
  std::mutex m1, m2;
  std::unique_lock<std::mutex> a(m1, std::defer_lock);
  std::unique_lock<std::mutex> b(m2, std::defer_lock);
  a.swap(b);
  std::cout << (a.mutex() == &m2 && b.mutex() == &m1) << "\n";
  return (a.mutex() == &m2) ? 0 : 1;
}
