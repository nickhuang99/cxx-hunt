// 04 std::stop_callback (P0660R10) — cppreference: .../en/cpp/thread/stop_callback.html
// Why: register a callable to run (once, synchronously in the requester) when stop is requested.
#include <stop_token>
#include <cstdio>
#include <atomic>

int main() {
    // typical: callback runs exactly once when request_stop() is called
    std::atomic<int> n{0};
    std::stop_source s;
    {
        std::stop_callback cb(s.get_token(), [&] { n.fetch_add(1); });
        printf("before=%d\n", n.load());
        bool r = s.request_stop();
        printf("fired=%d r=%d\n", n.load(), (int)r);
    }
    // boundary: callback destructor unregisters; a second request_stop is a no-op (false)
    printf("second=%d\n", (int)s.request_stop());

    // boundary: token already requested -> callback runs immediately in its constructor
    std::atomic<int> m{0};
    {
        std::stop_callback cb(s.get_token(), [&] { m.fetch_add(1); });
        printf("immediate=%d\n", m.load());
    }

    // boundary: callback on a never-requested source does NOT run
    std::atomic<int> k{0};
    {
        std::stop_source idle;
        std::stop_callback cb(idle.get_token(), [&] { k.fetch_add(1); });
    }
    printf("idle=%d\n", k.load());

    // boundary: callback on an empty (no-state) token never runs and is harmless
    std::atomic<int> e{0};
    {
        std::stop_token none;
        std::stop_callback cb(none, [&] { e.fetch_add(1); });
    }
    printf("empty_cb=%d\n", e.load());
    return 0;
}
