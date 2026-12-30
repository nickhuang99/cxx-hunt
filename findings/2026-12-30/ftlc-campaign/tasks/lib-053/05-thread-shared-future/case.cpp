#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::shared_future<int> sf = p.get_future().share();
  p.set_value(9);
  int a = sf.get(), b = sf.get();
  std::cout << a << b << " " << (sf.valid() ? 1 : 0) << "\n";
  return (a == 9 && b == 9 && sf.valid()) ? 0 : 1;
}
