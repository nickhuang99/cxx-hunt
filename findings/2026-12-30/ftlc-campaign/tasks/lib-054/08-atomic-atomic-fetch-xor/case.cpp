#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(0x0F);
  int r = a.fetch_xor(0x03);
  std::cout << r << " " << a.load() << "\n";
  return (r == 0x0F && a.load() == 0x0C) ? 0 : 1;
}
