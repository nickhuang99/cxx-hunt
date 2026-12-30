#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::unique_lock<std::mutex> u(m);
  bool t = u.try_lock();
  u.unlock();
  bool ok = u.try_lock();
  std::cout << t << " " << ok << "\n";
  return (!t && ok) ? 0 : 1;
}
