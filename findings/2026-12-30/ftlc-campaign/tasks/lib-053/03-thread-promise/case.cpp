#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(21);
  int v = f.get() * 2;
  std::cout << v << "\n";
  return v == 42 ? 0 : 1;
}
