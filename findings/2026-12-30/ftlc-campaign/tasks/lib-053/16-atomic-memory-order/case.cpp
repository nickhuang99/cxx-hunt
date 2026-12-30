#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  f.clear();
  std::cout << (f.test_and_set() == false) << "\n";
  return 0;
}
