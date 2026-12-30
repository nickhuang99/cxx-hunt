#include <cstdio>
// P2741R3: static_assert message may be a string literal or a constant expression of a class
// type with constexpr data() and size().
struct Msg {
    constexpr const char* data() const { return "value must be 1"; }
    constexpr unsigned long size() const { return 15; }
};
static_assert(1 == 1, "string literal message");
static_assert(1 == 1, Msg{});
int main() {
    printf("%d\n", 1);
    return 0;
}
