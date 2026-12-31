#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  int x = 0;
  {
    std::lock_guard<std::mutex> g(m);
    x = 5;
    std::cout << (x) << " ";
  }
  std::cout << x << "\n";
  return x == 5 ? 0 : 1;
}
