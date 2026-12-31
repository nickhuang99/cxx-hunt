#include <mutex>
#include <iostream>
int main() {
  std::mutex a, b;
  std::lock(a, b);
  a.unlock();
  b.unlock();
  bool ok = a.try_lock();
  if (ok) a.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
