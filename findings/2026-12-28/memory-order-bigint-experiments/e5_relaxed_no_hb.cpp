#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>

// Test: does a relaxed store become visible to a reader that keeps polling?
// (relaxed has no happens-before with the writer's other operations)
int main() {
    std::atomic<int> flag{0};
    int data = 0;
    int saw_flag_but_zero = 0, saw_flag = 0;
    for (int iter = 0; iter < 200000; ++iter) {
        flag.store(0, std::memory_order_relaxed);
        data = 0;
        std::thread w([&] {
            data = 42;
            flag.store(1, std::memory_order_relaxed);
        });
        while (flag.load(std::memory_order_relaxed) == 0) {}
        ++saw_flag;
        if (data == 0) ++saw_flag_but_zero;   // relaxed: data=42 not ordered before flag=1
        w.join();
    }
    std::cout << "relaxed: saw_flag=" << saw_flag
              << " data_still_0=" << saw_flag_but_zero << '\n';
}
