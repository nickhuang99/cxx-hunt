#include <future>
#include <iostream>
int main() {
  std::packaged_task<int()> a([] { return 1; });
  std::packaged_task<int()> b([] { return 2; });
  std::future<int> fa = a.get_future(), fb = b.get_future();
  a.swap(b);
  a(); b();
  std::cout << fa.get() << " " << fb.get() << "\n";
  return 0;
}
