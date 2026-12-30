// 02 std::stop_token (P0660R10) — cppreference: .../en/cpp/thread/stop_token.html
// Why: a copyable, shareable handle to a stop state so any thread can poll for cancellation.
#include <stop_token>
#include <cstdio>
#include <utility>

int main() {
    // boundary: default-constructed token owns no stop state
    std::stop_token empty;
    printf("empty=%d %d\n", (int)empty.stop_possible(), (int)empty.stop_requested());

    // typical: token from a stop_source; stop_possible true, stop_requested flips
    std::stop_source s;
    std::stop_token t = s.get_token();
    printf("poss=%d req=%d\n", (int)t.stop_possible(), (int)t.stop_requested());
    s.request_stop();
    printf("after=%d\n", (int)t.stop_requested());

    // copies share one state; equality compares the state, a token equals itself
    std::stop_token t2 = t;
    printf("eq=%d ne=%d self=%d\n", (int)(t == t2), (int)(t != empty), (int)(t == t));

    // boundary: swap with an empty token moves the stop state across
    std::stop_token t3;
    t3.swap(t);
    printf("swapped=%d %d\n", (int)t3.stop_requested(), (int)t.stop_possible());

    // boundary: a token from a moved-from source is still the same state (refcounted)
    std::stop_source s2;
    std::stop_token c2 = s2.get_token();
    std::stop_source mv(std::move(s2));
    printf("moved=%d %d\n", (int)c2.stop_possible(), (int)mv.get_token().stop_possible());
    return 0;
}
