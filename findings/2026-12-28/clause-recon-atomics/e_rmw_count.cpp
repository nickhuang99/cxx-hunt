#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
int main() {
    const int T = 4, N = 200000;
    std::atomic<int> a{0};
    std::vector<std::thread> th;
    for (int t = 0; t < T; ++t) th.emplace_back([&]{ for (int i=0;i<N;++i) a.fetch_add(1, std::memory_order_relaxed); });
    for (auto& x : th) x.join();
    std::cout << "atomic fetch_add(relaxed): " << a.load() << " (expected " << T*N << ")\n";
    volatile long c = 0;
    th.clear();
    for (int t = 0; t < T; ++t) th.emplace_back([&]{ for (int i=0;i<N;++i) ++c; });
    for (auto& x : th) x.join();
    std::cout << "plain ++counter: " << c << " (expected " << (long)T*N << ")\n";
}
