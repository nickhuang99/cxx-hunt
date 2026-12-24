#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

struct Three { char a[3]; };
static std::atomic<int>       gi{0};
static std::atomic<long long> g8{0};
static std::atomic<Three>     g3{Three{{0,0,0}}};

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
    for (int nthr : {1, 4})
    {
        double a = run(nthr, [&]{ for (int k = 0; k < N; ++k) { int v = gi.load(); gi.store(v + 1); } });
        double b = run(nthr, [&]{ for (int k = 0; k < N; ++k) { long long v = g8.load(); g8.store(v + 1); } });
        double c = run(nthr, [&]{ for (int k = 0; k < N; ++k) { Three v = g3.load(); g3.store(Three{{(char)(v.a[0] + 1), 1, 2}}); } });
        std::printf("%d thr x %d load+store: int %.3fs  long long %.3fs  Three(3B) %.3fs  (Three/long long = %.1fx)\n", nthr, N, a, b, c, c / b);
    }
    std::printf("is_lock_free: int=%d long long=%d Three=%d\n", (int)gi.is_lock_free(), (int)g8.is_lock_free(), (int)g3.is_lock_free());
}
