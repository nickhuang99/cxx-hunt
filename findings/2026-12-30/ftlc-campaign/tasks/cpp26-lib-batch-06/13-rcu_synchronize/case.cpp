// [saferecl.rcu.domain.func] / P2545R4 (C++26, <rcu>):
//   void rcu_synchronize(rcu_domain& dom = rcu_default_domain()) noexcept;
//   blocks until all earlier retirement callbacks on dom have completed.
#include <rcu>
#include <cstdio>
int main() {
  std::rcu_synchronize();
  std::rcu_synchronize(std::rcu_default_domain());
  std::printf("ok\n");
}
