#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(10);
  int r = a.fetch_add(5);
  std::cout << r << " " << a.load() << "\n";
  return (r == 10 && a.load() == 15) ? 0 : 1;
}
