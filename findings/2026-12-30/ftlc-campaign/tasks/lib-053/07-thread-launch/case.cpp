#include <future>
#include <iostream>
int main() {
  std::future<int> f = std::async(std::launch::deferred, []{ return 3; });
  std::cout << f.get() << "\n";
  std::future<int> g = std::async(std::launch::async, []{ return 4; });
  std::launch l = std::launch::async | std::launch::deferred;
  (void)l;
  return g.get() == 4 ? 0 : 1;
}
