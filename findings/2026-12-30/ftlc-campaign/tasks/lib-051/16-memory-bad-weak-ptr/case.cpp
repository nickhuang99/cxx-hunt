#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(1);
  std::weak_ptr<int> w(p);
  p.reset();
  try { auto s = w.lock(); std::cout << (s ? "got" : "null") << "\n"; return 0; }
  catch (const std::bad_weak_ptr&) { std::cout << "bad\n"; return 1; }
}
