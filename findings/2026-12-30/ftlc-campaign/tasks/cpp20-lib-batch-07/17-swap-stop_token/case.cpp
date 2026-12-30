// 17 swap(std::stop_token) (P0660R10)
// cppreference: .../en/cpp/thread/stop_token/swap2.html
// Why: noexcept constant-time swap of two tokens' stop states (ADL std::swap).
#include <stop_token>
#include <cstdio>
#include <type_traits>

int main() {
    std::stop_source s;
    std::stop_token a = s.get_token();
    std::stop_token b;                 // empty
    printf("pre=%d %d\n", (int)a.stop_possible(), (int)b.stop_possible());
    swap(a, b);
    printf("post=%d %d\n", (int)a.stop_possible(), (int)b.stop_possible());
    printf("nothrow=%d\n", (int)std::is_nothrow_swappable_v<std::stop_token>);

    // boundary: self-swap is safe
    b.swap(b);
    printf("self=%d\n", (int)b.stop_possible());

    // boundary: swapping two distinct owned tokens exchanges identity
    std::stop_source s2;
    std::stop_token c = s.get_token(), d = s2.get_token();
    swap(c, d);
    printf("swap2=%d %d\n", (int)(c == d), (int)(c == s2.get_token()));
    return 0;
}
