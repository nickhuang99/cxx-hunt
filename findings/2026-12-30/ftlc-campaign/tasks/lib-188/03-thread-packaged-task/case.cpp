#include <future>
#include <iostream>
int main() {
  std::packaged_task<int(int)> pt([](int x) { return x * 2; });
  std::future<int> f = pt.get_future();
  std::thread t(std::move(pt), 21);
  t.join();
  std::cout << f.get() << "\n";
  return f.get() == 42 ? 0 : 1;
}
