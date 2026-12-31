#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(7);
  std::cout << f.get() << "\n";
  return f.get() == 7 ? 0 : 1;
}
