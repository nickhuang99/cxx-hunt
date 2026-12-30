#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(5);
  int exp = 5;
  bool ok = a.compare_exchange_strong(exp, 6);
  int exp2 = 5;
  bool bad = a.compare_exchange_strong(exp2, 7);
  std::cout << ok << " " << bad << " " << exp2 << " " << a.load() << "\n";
  return (ok && !bad && exp2 == 6) ? 0 : 1;
}
