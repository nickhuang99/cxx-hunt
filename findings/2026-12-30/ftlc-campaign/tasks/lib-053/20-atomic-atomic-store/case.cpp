#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  a.store(7);
  std::cout << a.load() << "\n";
  return a.load() == 7 ? 0 : 1;
}
