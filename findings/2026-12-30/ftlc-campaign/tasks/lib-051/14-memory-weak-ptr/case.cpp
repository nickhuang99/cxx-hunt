#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(7);
  std::weak_ptr<int> w(p);
  std::shared_ptr<int> s = w.lock();
  bool ok = s && *s == 7 && !w.expired();
  w.reset();
  std::cout << ok << " " << w.expired() << "\n";
  return (ok && w.expired()) ? 0 : 1;
}
