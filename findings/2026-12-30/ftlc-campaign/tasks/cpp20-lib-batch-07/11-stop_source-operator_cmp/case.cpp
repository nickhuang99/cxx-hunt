// 11 operator==(std::stop_source) (P0660R10)
// cppreference: .../en/cpp/thread/stop_source/operator_cmp.html
// Why: two stop_sources are equal iff they share the same stop state (C++20 operator==, !=).
#include <stop_token>
#include <cstdio>

int main() {
    std::stop_source a, b;
    std::stop_source a2 = a;          // shares a's state
    printf("same=%d diff=%d\n", (int)(a == a2), (int)(a == b));
    printf("ne=%d %d\n", (int)(a != a2), (int)(a != b));

    // boundary: a copy stays equal even after one side requests stop
    a2.request_stop();
    printf("still=%d\n", (int)(a == a2));

    // boundary: moving the source keeps the shared state
    std::stop_source m(std::move(a2));
    printf("after_move=%d\n", (int)(a == m));

    // boundary: two nostopstate sources own nothing — do they compare equal?
    std::stop_source n1(std::nostopstate), n2(std::nostopstate);
    printf("nostop=%d %d\n", (int)(n1 == n2), (int)(n1.get_token() == n2.get_token()));
    return 0;
}
