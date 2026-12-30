#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::lock_guard<std::mutex> g(m);
  std::cout << "mutex\n";
  return 0;
}
