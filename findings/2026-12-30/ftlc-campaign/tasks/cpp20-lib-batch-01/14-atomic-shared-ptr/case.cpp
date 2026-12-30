#include <memory>
#include <atomic>
#include <cstdio>
int main() {
  std::shared_ptr<int> p = std::make_shared<int>(42);
  std::atomic<std::shared_ptr<int>> ap{std::move(p)};
  auto q = ap.load();
  std::shared_ptr<int> exp = std::make_shared<int>(1);
  bool ok = ap.compare_exchange_strong(exp, std::make_shared<int>(2));
  ap.store(std::make_shared<int>(9));
  printf("q=%d ok=%d now=%d\n", *q, (int)ok, *ap.load());
  return 0;
}
