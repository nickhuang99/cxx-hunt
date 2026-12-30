// [saferecl.rcu.domain] / P2545R4 (C++26, <rcu>):
//   class rcu_domain { void lock() noexcept; bool try_lock() noexcept; void unlock() noexcept; };
#include <rcu>
#include <cstdio>
int main() {
  std::rcu_domain d;
  d.lock();
  d.unlock();
  std::printf("try_lock=%d\n", (int)d.try_lock());
  d.unlock();
}
