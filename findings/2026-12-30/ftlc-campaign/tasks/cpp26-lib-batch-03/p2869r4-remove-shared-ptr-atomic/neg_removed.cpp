#include <memory>
#include <cstdio>
// P2869R4 negative probe: std::atomic_load(shared_ptr*) is removed in C++26 (must be ill-formed)
int main() {
  std::shared_ptr<int> sp = std::make_shared<int>(1);
  std::shared_ptr<int> q = std::atomic_load(&sp);
  printf("%d\n", *q);
  return 0;
}
