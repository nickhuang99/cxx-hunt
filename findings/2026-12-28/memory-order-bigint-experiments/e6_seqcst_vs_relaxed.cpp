#include <atomic>
#include <iostream>
#include <thread>

int main() {
    for (int mode = 0; mode < 2; ++mode) {
        int bad = 0;
        const int N = 200000;
        for (int iter = 0; iter < N; ++iter) {
            std::atomic<int> flag{0};
            int data = 0;
            std::thread w([&] {
                data = 42;
                if (mode == 0) flag.store(1, std::memory_order_relaxed);
                else           flag.store(1, std::memory_order_release);
            });
            while ((mode == 0 ? flag.load(std::memory_order_relaxed)
                              : flag.load(std::memory_order_acquire)) == 0) {}
            if (data == 0) ++bad;
            w.join();
        }
        std::cout << (mode == 0 ? "relaxed/relaxed" : "release/acquire")
                  << ": data seen 0 after flag=1 : " << bad << "/" << N << '\n';
    }
}
