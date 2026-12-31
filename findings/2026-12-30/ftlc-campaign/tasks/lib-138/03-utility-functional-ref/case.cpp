#include <functional>
#include <cstdio>
int main() {
    int x = 1;
    auto r = std::ref(x);
    r.get() = 5;
    std::cref(x).get();               // read-only view
    std::printf("x=%d\n", x);
    return 0;
}
