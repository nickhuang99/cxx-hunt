#include <future>
#include <iostream>
int main() {
  std::promise<int> a, b;
  std::future<int> fa = a.get_future(), fb = b.get_future();
  a.swap(b);
  b.set_value(3);
  a.set_value(4);
  std::cout << fa.get() << " " << fb.get() << "\n";
  return 0;
}
