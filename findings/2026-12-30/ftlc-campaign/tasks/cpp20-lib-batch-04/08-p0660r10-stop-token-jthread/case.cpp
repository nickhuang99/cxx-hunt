// P0660R10 std::stop_token and std::jthread
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/jthread.html
// Why: cooperative cancellation tokens + a thread type that requests stop and joins on destruction.
#include <thread>
#include <stop_token>
#include <atomic>
#include <cstdio>

int main() {
    std::stop_source src;
    std::stop_token tok = src.get_token();
    int sr0 = tok.stop_requested(), sp0 = tok.stop_possible();
    printf("init=%d %d\n", sr0, sp0);
    int req1 = src.request_stop(), req2 = src.request_stop();
    printf("after=%d %d %d\n", (int)tok.stop_requested(), req1, req2);
    std::atomic<int> cb{0};
    { std::stop_callback cbk(tok, [&]{ cb++; }); }   // runs immediately since already requested
    printf("cb=%d\n", cb.load());

    std::atomic<int> ran{0};
    {
        std::jthread jt([&](std::stop_token st) {
            while (!st.stop_requested()) { ran++; }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        printf("j1 joinable=%d\n", (int)jt.joinable());
        jt.request_stop();
    }
    printf("j_ran=%d\n", ran.load() > 0);

    std::atomic<int> v{0};
    std::jthread t2([&]{ v = 7; });
    t2.join();
    printf("v=%d joinable=%d\n", v.load(), (int)t2.joinable());

    std::stop_token none;
    printf("none=%d %d eq=%d\n", (int)none.stop_possible(), (int)none.stop_requested(),
           (int)(tok == src.get_token()));
    return 0;
}
