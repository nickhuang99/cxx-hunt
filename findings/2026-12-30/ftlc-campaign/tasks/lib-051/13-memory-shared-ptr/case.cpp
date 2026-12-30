#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(10);
  auto q = p;
  std::weak_ptr<int> w = p;
  std::cout << *p << " " << q.use_count() << " " << w.use_count() << " " << w.expired() << "\n";
  p.reset();
  q.reset();
  std::cout << w.expired() << "\n";
  return w.expired() ? 0 : 1;
}
