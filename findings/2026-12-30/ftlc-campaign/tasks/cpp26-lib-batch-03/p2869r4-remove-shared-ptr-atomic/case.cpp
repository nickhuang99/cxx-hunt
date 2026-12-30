#include <memory>
#include <cstdio>
// P2869R4: removing deprecated shared_ptr atomic access APIs — positive case: atomic<shared_ptr> (P0718R2) still works
int main() {
  std::shared_ptr<int> sp = std::make_shared<int>(1);
  std::atomic<std::shared_ptr<int>> a{sp};
  auto q = a.load();
  printf("%d %d\n", *q, (int)q.use_count());
  return 0;
}
