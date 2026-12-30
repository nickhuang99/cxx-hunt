// [saferecl.rcu.domain.func] / P2545R4 (C++26, <rcu>):
//   rcu_domain& rcu_default_domain() noexcept; returns a reference to a static-duration object.
#include <rcu>
#include <cstdio>
int main() {
  std::rcu_domain& a = std::rcu_default_domain();
  std::rcu_domain& b = std::rcu_default_domain();
  std::printf("same=%d\n", (int)(&a == &b));
}
