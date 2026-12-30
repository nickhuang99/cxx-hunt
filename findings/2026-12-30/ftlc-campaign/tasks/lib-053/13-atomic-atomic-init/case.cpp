#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test_and_set();
  bool b = f.test_and_set();
  std::cout << a << b << "\n";
  f.clear();
  return (!a && b) ? 0 : 1;
}
