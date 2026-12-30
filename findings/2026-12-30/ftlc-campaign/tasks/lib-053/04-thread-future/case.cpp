#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(5);
  bool ok = f.valid();
  int v = f.get();
  std::cout << ok << " " << v << " " << f.valid() << "\n";
  return (ok && v == 5 && !f.valid()) ? 0 : 1;
}
