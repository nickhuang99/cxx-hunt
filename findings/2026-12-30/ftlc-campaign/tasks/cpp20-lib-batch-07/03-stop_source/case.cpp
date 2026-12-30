// 03 std::stop_source (P0660R10) — cppreference: .../en/cpp/thread/stop_source.html
// Why: the owner side of a stop state — request_stop() is idempotent and visible to every token.
#include <stop_token>
#include <cstdio>
#include <utility>

int main() {
    // typical: default stop_source owns a fresh state, not requested yet
    std::stop_source s;
    printf("poss=%d req=%d\n", (int)s.stop_possible(), (int)s.stop_requested());
    bool r1 = s.request_stop();
    bool r2 = s.request_stop();                 // boundary: second request returns false
    printf("r1=%d r2=%d req=%d\n", (int)r1, (int)r2, (int)s.stop_requested());
    printf("tok=%d\n", (int)s.get_token().stop_requested());

    // boundary: nostopstate_t-constructed source owns nothing
    std::stop_source none(std::nostopstate);
    printf("none=%d %d %d\n", (int)none.stop_possible(), (int)none.stop_requested(),
           (int)none.request_stop());

    // copy/move share the same stop state
    std::stop_source a;
    std::stop_source b = a;
    std::stop_source c(std::move(a));
    b.request_stop();
    printf("shared=%d %d\n", (int)c.stop_requested(), (int)(b.get_token() == c.get_token()));

    // boundary: token obtained before request_stop sees the later request
    std::stop_source e;
    std::stop_token et = e.get_token();
    bool before = et.stop_requested();
    e.request_stop();
    printf("before=%d after=%d\n", (int)before, (int)et.stop_requested());
    return 0;
}
