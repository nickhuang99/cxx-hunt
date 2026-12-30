#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(0x0C);
  int r = a.fetch_or(0x03);
  std::cout << r << " " << a.load() << "\n";
  return (r == 0x0C && a.load() == 0x0F) ? 0 : 1;
}
