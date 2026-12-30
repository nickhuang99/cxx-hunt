#include <memory>
#include <iostream>
struct S : std::enable_shared_from_this<S> { int v = 3; };
int main() {
  auto p = std::make_shared<S>();
  auto q = p->shared_from_this();
  std::cout << q->v << " " << p.use_count() << "\n";
  return (q.use_count() == 2 && q->v == 3) ? 0 : 1;
}
