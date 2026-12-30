// 13 std::nostopstate / std::nostopstate_t (P0660R10)
// cppreference: .../en/cpp/thread/stop_source/nostopstate.html
// Why: a disambiguating tag so a stop_source can be built that owns NO stop state at all.
#include <stop_token>
#include <cstdio>
#include <type_traits>

int main() {
    // typical: tag type + tag literal
    static_assert(std::is_empty_v<std::nostopstate_t>);
    std::stop_source s(std::nostopstate);
    printf("prob=%d req=%d\n", (int)s.stop_possible(), (int)s.stop_requested());

    // boundary: request_stop on a stop-state-less source fails (returns false)
    printf("req_ret=%d\n", (int)s.request_stop());
    printf("tok=%d %d\n", (int)s.get_token().stop_possible(), (int)s.get_token().stop_requested());
    return 0;
}
