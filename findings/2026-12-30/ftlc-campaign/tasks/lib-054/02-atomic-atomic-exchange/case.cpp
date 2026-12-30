#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  int old = a.exchange(9);
  std::cout << old << " " << a.load() << "\n";
  return (old == 1 && a.load() == 9) ? 0 : 1;
}
