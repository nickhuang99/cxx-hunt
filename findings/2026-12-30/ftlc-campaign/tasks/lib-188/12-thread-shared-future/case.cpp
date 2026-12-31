#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::shared_future<int> sf = p.get_future().share();
  p.set_value(9);
  std::shared_future<int> g = sf;
  std::cout << sf.get() << " " << g.get() << "\n";
  return sf.valid() ? 0 : 1;
}
