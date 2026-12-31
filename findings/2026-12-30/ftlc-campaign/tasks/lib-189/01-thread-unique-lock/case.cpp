#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  int x = 0;
  {
    std::unique_lock<std::mutex> lk(m);
    x = 1;
  }
  std::cout << x << "\n";
  return x == 1 ? 0 : 1;
}
