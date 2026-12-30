// 04-weak_ptr_atomic — std::atomic<std::weak_ptr<T>>  (P0718R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <atomic>
#include <cstdio>
int main() {
    std::atomic<std::weak_ptr<int>> a;
    auto p = std::make_shared<int>(11);
    a.store(p);
    auto l = a.load().lock();
    auto old = a.exchange(std::weak_ptr<int>(p));
    std::shared_ptr<int> keep = std::make_shared<int>(12);
    std::weak_ptr<int> exp = a.load(), des = keep;
    bool ok = a.compare_exchange_strong(exp, des);
    std::printf("l=%d ok=%d now=%d old_lock=%d\n", l ? *l : -1, (int)ok, *a.load().lock(), old.lock() ? *old.lock() : -1);
    std::printf("lockfree=%d\n", (int)std::atomic<std::weak_ptr<int>>::is_always_lock_free);
    std::atomic<std::weak_ptr<int>> b{std::weak_ptr<int>(p)};
    p.reset();
    std::printf("expired=%d use=%d\n", (int)b.load().expired(), (int)b.load().use_count());
}
