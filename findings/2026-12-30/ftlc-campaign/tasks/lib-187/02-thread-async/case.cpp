#include <future>
#include <iostream>
int main() {
  std::future<int> f = std::async(std::launch::async, [] { return 7; });
  std::cout << f.get() << "\n";
  return 0;
}
