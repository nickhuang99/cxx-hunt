#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(10);
  int r = a.fetch_sub(3);
  std::cout << r << " " << a.load() << "\n";
  return (r == 10 && a.load() == 7) ? 0 : 1;
}
