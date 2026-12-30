#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(3);
  std::atomic<int> b{4};
  std::atomic<int> c = ATOMIC_VAR_INIT(5);
  std::cout << a.load() << b.load() << c.load() << "\n";
  return (a.load() == 3 && b.load() == 4 && c.load() == 5) ? 0 : 1;
}
