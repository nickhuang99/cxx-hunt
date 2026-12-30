// [saferecl.rcu.general] / P2545R4 (C++26, <rcu>):
//   template<class T, class D = default_delete<T>> void rcu_retire(T* p, D d = D(), rcu_domain& dom = rcu_default_domain());
//   schedules defer(delete) of p; rcu_synchronize() waits for all prior retirements.
#include <rcu>
#include <cstdio>
int main() {
  int* p = new int(42);
  std::rcu_retire(p);
  std::rcu_synchronize();
  std::printf("ok\n");
}
