#include <mutex>
#include <iostream>
int main() {
  std::mutex m1, m2;
  {
    std::scoped_lock<std::mutex, std::mutex> sl(m1, m2);
  }
  bool ok = m1.try_lock();
  if (ok) m1.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
