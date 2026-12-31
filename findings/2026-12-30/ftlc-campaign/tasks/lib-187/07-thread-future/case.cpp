#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(11);
  std::cout << f.get() << " " << f.valid() << "\n";
  return 0;
}
