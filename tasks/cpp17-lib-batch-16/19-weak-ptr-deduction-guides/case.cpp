// deduction guide for std::weak_ptr (C++17, P0433R2): weak_ptr(shared_ptr<T>) -> weak_ptr<T>
#include <memory>
#include <cstdio>
#include <type_traits>
int main() {
  auto sp = std::make_shared<int>(42);
  std::weak_ptr w{sp};
  static_assert(std::is_same<decltype(w), std::weak_ptr<int>>::value, "weak_ptr guide");
  std::shared_ptr<const int> csp = std::make_shared<int>(9);
  std::weak_ptr wc{csp};
  static_assert(std::is_same<decltype(wc), std::weak_ptr<const int>>::value, "weak_ptr<const> guide");
  std::weak_ptr w2 = w; // copy (no deduction involved)
  printf("locked=%d const=%d expired=%d\n", *w.lock(), *wc.lock(), w2.expired() ? 1 : 0);
  return 0;
}
