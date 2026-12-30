// 03-shared_ptr_atomic — std::atomic<std::shared_ptr<T>>  (P0718R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <atomic>
#include <cstdio>
#include <thread>
int main() {
    std::atomic<std::shared_ptr<int>> a;
    auto p = std::make_shared<int>(1);
    a.store(p);
    auto q = a.load();
    auto old = a.exchange(std::make_shared<int>(2));
    std::shared_ptr<int> exp = a.load();
    std::shared_ptr<int> des = std::make_shared<int>(3);
    bool ok = a.compare_exchange_strong(exp, des);
    std::printf("q=%d old=%d ok=%d now=%d use=%d,%d\n", *q, *old, (int)ok, *a.load(), (int)q.use_count(), (int)old.use_count());
    std::printf("lockfree=%d\n", (int)std::atomic<std::shared_ptr<int>>::is_always_lock_free);
#ifdef __cpp_lib_atomic_shared_ptr
    std::printf("ftm=%ld\n", (long)__cpp_lib_atomic_shared_ptr);
#else
    std::printf("ftm=none\n");
#endif
    std::atomic<std::shared_ptr<int>> b{std::make_shared<int>(7)};
    std::thread t([&]{ b.store(std::make_shared<int>(8)); });
    t.join();
    std::printf("thread=%d\n", *b.load());
}
