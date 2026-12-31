#include <type_traits>
#include <cstring>
#include <cstdio>
struct TC { int a; double b; };
struct NotTC { int a; NotTC& operator=(const NotTC&) { return *this; } };
int main() {
    TC x; x.a = 7; x.b = 2.5;
    TC y;
    std::memcpy(&y, &x, sizeof x);
    std::printf("tc=%d not=%d a=%d b=%.1f\n", (int)std::is_trivially_copyable<TC>::value,
                (int)std::is_trivially_copyable<NotTC>::value, y.a, y.b);
    return 0;
}
