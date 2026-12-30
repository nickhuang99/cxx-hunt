// 12 swap(std::stop_source) (P0660R10)
// cppreference: .../en/cpp/thread/stop_source/swap2.html
// Why: constant-time, noexcept exchange of the two sources' stop states (adl global swap).
#include <stop_token>
#include <cstdio>
#include <utility>
#include <type_traits>

int main() {
    std::stop_source a, b;
    a.request_stop();                 // a: requested, b: not requested
    printf("pre=%d %d\n", (int)a.stop_requested(), (int)b.stop_requested());
    swap(a, b);                       // ADL std::swap overloading via stop_source::swap
    printf("post=%d %d\n", (int)a.stop_requested(), (int)b.stop_requested());

    // boundary: member swap is noexcept and is a self-swap safe operation
    a.swap(a);
    printf("self=%d\n", (int)a.stop_requested());

    // noexcept trait check (three-way consistent)
    printf("nothrow=%d\n", (int)std::is_nothrow_swappable_v<std::stop_source>);

    // boundary: swapping with a nostopstate source transfers the owned state
    std::stop_source c(std::nostopstate);
    swap(c, b);
    printf("none_split=%d %d\n", (int)c.stop_possible(), (int)b.stop_possible());
    return 0;
}
