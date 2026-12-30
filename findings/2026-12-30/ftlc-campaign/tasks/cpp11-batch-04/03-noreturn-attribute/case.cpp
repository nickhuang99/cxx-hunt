// 03-noreturn-attribute — positive penetrating case (N2761, [[noreturn]], C++11)
// Exercises: [[noreturn]] on a function (declaration+definition), on a member
// function, in a conditional call path, and the attribute path where the
// call makes the following code unreachable (no spurious warnings/errors).
#include <cstdio>
#include <cstdlib>

[[noreturn]] void die(int c) {
    std::printf("die %d\n", c);
    std::exit(c);
}

[[noreturn]] void die2();

void die2() {
    std::printf("die2\n");
    std::exit(3);
}

int classify(int x) {
    if (x < 0) die(-x);
    return x * 2;
}

struct R {
    [[noreturn]] void fail() const { std::printf("fail\n"); std::exit(4); }
};

int main() {
    std::printf("classify %d\n", classify(5));
    R r;
    int k = 2;
    if (k == 0) r.fail();
    if (k == 9) die2();
    std::printf("tail\n");
    die(1);
}
