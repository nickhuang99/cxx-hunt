// N4508 — std::shared_mutex (untimed). Multiple shared readers, exclusive writer; lock_guard/unique_lock/shared_lock.
#include <cstdio>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <vector>

class Counter {
  mutable std::shared_mutex mu_;
  int v_ = 0;
public:
  int get() const {
    std::shared_lock<std::shared_mutex> lk(mu_);
    return v_;
  }
  void inc() {
    std::unique_lock<std::shared_mutex> lk(mu_);
    ++v_;
  }
  void set(int v) { std::lock_guard<std::shared_mutex> lk(mu_); v_ = v; }
  int shared_nested() const {
    // two distinct shared locks from the same thread are NOT allowed to nest with shared_mutex
    // (that is recursive_mutex territory); instead take one and read twice.
    std::shared_lock<std::shared_mutex> a(mu_);
    int x = v_;
    return x + v_;
  }
};

int main() {
  static_assert(!std::is_copy_constructible<std::shared_mutex>::value, "not copyable");
  static_assert(!std::is_move_constructible<std::shared_mutex>::value, "not movable");
  std::shared_mutex m;

  // manual lock/unlock: exclusive
  m.lock();
  bool try_lock_fail = true;
  std::thread probe([&] { try_lock_fail = m.try_lock(); if (try_lock_fail) m.unlock(); });
  probe.join();  // main still holds the exclusive lock -> child must fail
  m.unlock();

  // exclusive must also fail while a reader holds shared
  m.lock_shared();
  bool try_lock_fail2 = true;
  std::thread probe2([&] { try_lock_fail2 = m.try_lock(); if (try_lock_fail2) m.unlock(); });
  probe2.join();
  m.unlock_shared();

  // concurrent readers do not block each other; a writer waits
  Counter c;
  c.set(5);
  std::vector<std::thread> readers;
  for (int i = 0; i < 4; i++)
    readers.emplace_back([&] { for (int k = 0; k < 200; k++) { (void)c.get(); (void)c.shared_nested(); } });
  std::thread writer([&] { for (int k = 0; k < 200; k++) c.inc(); });
  for (auto& t : readers) t.join();
  writer.join();
  std::printf("shared_mutex final=%d shared=%d try=%d/%d\n", c.get(), c.shared_nested(), (int)try_lock_fail, (int)try_lock_fail2);
  return 0;
}
