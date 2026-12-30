#include <cstdio>
// P2552R3: standard attributes are not ignorable -- their arguments and placement must be checked.
[[deprecated("old api")]] void old_api() {}
[[nodiscard("check me")]] int g() { return 3; }
[[noreturn]] void die();
[[maybe_unused]] int unused_ok = 0;
int main() {
    old_api();
    printf("%d\n", g());
    return 0;
}
