#include <mutex>
#include <iostream>
int main() {
  std::mutex a, b, c;
  std::unique_lock<std::mutex> la;
  std::unique_lock<std::mutex> lb;
  std::unique_lock<std::mutex> lc;
  int r = std::try_lock(la, lb, lc);
  std::cout << r << "\n";
  return r == -1 ? 0 : 1;
}
