#include <memory>
#include <iostream>
int main() {
  std::unique_ptr<int> p(new int(3));
  std::shared_ptr<int> s = std::move(p);
  std::cout << *s << " " << (p == nullptr) << "\n";
  return *s == 3 ? 0 : 1;
}
