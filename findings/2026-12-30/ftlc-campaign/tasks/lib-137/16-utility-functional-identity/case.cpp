#include <functional>
#include <cstdio>
int main() {
    std::identity id;
    int x = 42;
    int& r = id(x);
    r = 43;
    std::printf("x=%d same_obj=%d\n", x, (int)(&r == &x));
    return 0;
}
