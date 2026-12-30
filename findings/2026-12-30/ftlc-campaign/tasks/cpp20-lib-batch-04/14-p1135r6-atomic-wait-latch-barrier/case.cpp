// P1135R6 Atomic waiting/notifying, std::counting_semaphore, std::latch, std::barrier
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/latch.html ; atomic_wait.html ; barrier.html ; counting_semaphore.html
// Why: synchronous thread coordination primitives (wait/notify, single-use latch, reusable barrier, semaphore).
#include <atomic>
#include <latch>
#include <barrier>
#include <semaphore>
#include <thread>
#include <vector>
#include <cstdio>

int main() {
    std::atomic<int> a{0};
    std::thread t1([&]{ a.store(1); a.notify_one(); });
    a.wait(0);
    t1.join();
    printf("atomic=%d\n", a.load());

    std::latch l(3);
    std::vector<std::thread> ts;
    for (int i = 0; i < 3; ++i) ts.emplace_back([&]{ l.count_down(); });
    l.wait();
    for (auto& t : ts) t.join();
    l.wait();
    printf("latch_ok=1\n");

    // barrier: 2 phases via a 2-thread barrier with a completion function
    int phases = 0;
    std::barrier bar(2, [&]() noexcept { ++phases; });
    std::thread t2([&]{ bar.arrive_and_wait(); bar.arrive_and_wait(); });
    bar.arrive_and_wait();
    bar.arrive_and_wait();
    t2.join();
    printf("barrier_phases=%d\n", phases);

    // counting_semaphore release/acquire & try_acquire on zero capacity
    std::counting_semaphore<4> sem(0);
    printf("try0=%d\n", (int)sem.try_acquire());
    sem.release(2);
    sem.acquire();
    sem.acquire();
    printf("sem_after=%d\n", (int)sem.try_acquire());
    // binary_semaphore
    std::binary_semaphore bs(1);
    bs.acquire();
    bs.release();
    printf("bin=1\n");
    return 0;
}
