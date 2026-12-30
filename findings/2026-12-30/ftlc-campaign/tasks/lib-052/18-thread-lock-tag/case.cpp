#include <mutex>
#include <type_traits>
#include <iostream>
int main() {
  std::defer_lock_t a;
  std::try_to_lock_t b;
  std::adopt_lock_t c;
  static_assert(std::is_same<std::remove_cv<decltype(std::defer_lock)>::type, std::defer_lock_t>::value, "d");
  static_assert(std::is_same<std::remove_cv<decltype(std::try_to_lock)>::type, std::try_to_lock_t>::value, "t");
  static_assert(std::is_same<std::remove_cv<decltype(std::adopt_lock)>::type, std::adopt_lock_t>::value, "a");
  std::mutex m;
  std::unique_lock<std::mutex> u(m, a);
  bool ok = std::is_same<decltype(b), std::try_to_lock_t>::value;
  (void)c;
  m.lock(); m.unlock();
  u.lock(); u.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
