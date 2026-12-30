#include <cstdio>
// P2361R6: string literals in static_assert / attributes are unevaluated strings:
// no encoding prefix, only simple escapes / UCNs.
struct Msg {
    constexpr const char* data() const { return "template constraint"; }
    constexpr unsigned long size() const { return 19; }
};
static_assert(1 == 1, "plain message");
static_assert(1 == 1, "escaped\u00e9");
static_assert(1 == 1, Msg{});
[[deprecated("use g()")]] void f() {}
[[nodiscard("check result")]] int g() { return 7; }
int main() {
    f();
    printf("%d\n", g());
    return 0;
}
