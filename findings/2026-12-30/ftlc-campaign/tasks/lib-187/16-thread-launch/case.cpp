#include <future>
#include <iostream>
int main() {
  int ran = 0;
  std::future<int> f = std::async(std::launch::deferred, [&] { ++ran; return 5; });
  std::cout << (ran == 0) << " ";
  int v = f.get();
  std::cout << v << " " << ran << "\n";
  return (v == 5 && ran == 1) ? 0 : 1;
}
