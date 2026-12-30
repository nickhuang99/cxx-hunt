// [saferecl.rcu.domain.func] / P2545R4 (C++26, <rcu>):
//   void rcu_barrier(rcu_domain& dom = rcu_default_domain()) noexcept;
#include <rcu>
#include <cstdio>
int main() {
  std::rcu_barrier();
  std::rcu_barrier(std::rcu_default_domain());
  std::printf("ok\n");
}
