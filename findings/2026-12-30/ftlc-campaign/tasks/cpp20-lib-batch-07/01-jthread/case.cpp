// 01 std::jthread (P0660R10) — cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/jthread.html
// Why: a thread that owns a stop_source and, on destruction, calls request_stop() then join(),
//      so cooperative cancellation + lifetime are tied to the object.
#include <thread>
#include <stop_token>
#include <atomic>
#include <cstdio>
#include <chrono>
#include <utility>

int main() {
    // typical: jthread injects a stop_token; destructor requests stop and joins
    std::atomic<int> ticks{0};
    {
        std::jthread jt([&](std::stop_token st) {
            while (!st.stop_requested()) { ticks.fetch_add(1); std::this_thread::yield(); }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        bool jb = jt.joinable();
        jt.request_stop();
        printf("joinable=%d\n", (int)jb);
    } // dtor: request_stop + join
    printf("ticks_pos=%d\n", ticks.load() > 0);

    // boundary: default-constructed jthread is not joinable, has empty id, no stop state
    std::jthread d;
    std::stop_token dt = d.get_stop_token();
    printf("def=%d %d %d\n", (int)d.joinable(), (int)dt.stop_possible(),
           (int)(d.get_id() == std::thread::id()));

    // typical: get_stop_source()/request_stop() reaches the token seen by the thread
    std::atomic<int> saw_req{-1};
    {
        std::jthread jt([&](std::stop_token st) {
            while (!st.stop_requested()) std::this_thread::yield();
            saw_req = 1;
        });
        bool r = jt.request_stop();
        printf("req=%d same=%d\n", (int)r,
               (int)(jt.get_stop_source().get_token() == jt.get_stop_token()));
    }
    printf("saw_req=%d\n", saw_req.load());

    // boundary: join() then joinable()==false; move leaves source empty
    std::jthread j2([]{});
    bool jb1 = j2.joinable();
    j2.join();
    printf("after_join=%d %d\n", (int)jb1, (int)j2.joinable());
    std::jthread j3([]{});
    std::jthread j4(std::move(j3));
    printf("mv=%d %d\n", (int)j3.joinable(), (int)j4.joinable());
    return 0;
}
