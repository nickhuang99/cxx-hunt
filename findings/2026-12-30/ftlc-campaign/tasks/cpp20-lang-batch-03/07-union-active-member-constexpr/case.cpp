#include <cstdio>
// P1330R0: changing the active member of a union inside constexpr
union U {
    int i;
    float f;
    unsigned char c;
    constexpr U() : i(1) {}
    constexpr U(int) : i(0) {}
    constexpr ~U() {}
};
constexpr int switch_member() {
    U u;
    u.i = 42;
    int a = u.i;
    u.f = 1.5f;                      // trivial assignment switches active member
    int b = (int)(u.f * 2);
    u.i = 7;
    int c = u.i;
    return a + b + c;
}
constexpr int member_read_after_switch() {
    U u;
    u.i = 1;
    u.c = 65;          // now active member is c
    return u.c + u.i;  // reading inactive u.i (common initial sequence not shared): ill-formed in constexpr
}
static_assert(switch_member() == 42 + 3 + 7);
int main() {
    std::printf("%d\n", switch_member());
    return 0;
}
