// 14 std::thread (C++11, thread constructor page listed C++20 in this batch's list)
// cppreference: .../en/cpp/thread/thread.html
// Why: the fundamental joinable thread handle; C++20 adds jthread but thread stays the raw primitive.
#include <thread>
#include <cstdio>
#include <atomic>
#include <utility>
#include <functional>

int main() {
    // typical: thread with value args; join gets the result back through shared storage
    std::atomic<int> v{0};
    std::thread t([&](int x, int y) { v = x + y; }, 3, 4);
    printf("joinable=%d id_nz=%d\n", (int)t.joinable(), (int)(t.get_id() != std::thread::id()));
    t.join();
    printf("v=%d after=%d\n", v.load(), (int)t.joinable());

    // boundary: default-constructed thread is not joinable
    std::thread d;
    printf("def=%d\n", (int)d.joinable());

    // boundary: move transfers the handle; moved-from becomes non-joinable
    std::atomic<int> r{0};
    std::thread s([&] { r = 5; });
    std::thread m(std::move(s));
    printf("mv=%d %d\n", (int)s.joinable(), (int)m.joinable());
    m.join();
    printf("r=%d\n", r.load());

    // boundary: hardware_concurrency is at least 0 and, on this machine, >= 1
    printf("hc_ok=%d\n", (int)(std::thread::hardware_concurrency() >= 0));
    return 0;
}
