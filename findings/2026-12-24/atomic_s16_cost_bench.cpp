#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

struct S16 { long long a, b; };
static std::atomic<S16> g16{S16{0,0}};
static std::atomic<long long> g8{0};

template <class F> double run(int nthr, F f)
{
    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::thread> ts;
    for (int i = 0; i < nthr; ++i) ts.emplace_back(f);
    for (auto& t : ts) t.join();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
}
int main()
{
    const int N = 300000;
    double b = run(4, [&]{ for (int k = 0; k < N; ++k) { long long v = g8.load(); g8.store(v + 1); } });
    double c = run(4, [&]{ for (int k = 0; k < N; ++k) { S16 v = g16.load(); g16.store(S16{v.a + 1, v.b + 1}); } });
    std::printf("4 thr x %d load+store: long long(lock-free) %.3fs | S16(16B) %.3fs ratio %.1fx | is_lock_free(S16)=%d is_always=%d\n",
        N, b, c, c / b, (int)g16.is_lock_free(), (int)std::atomic<S16>::is_always_lock_free);
}
