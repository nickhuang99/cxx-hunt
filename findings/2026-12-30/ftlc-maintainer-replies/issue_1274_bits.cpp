#include <cstdio>

struct Bits {
    int a : 5;
    int b : 7;
};

int main() {
    const Bits s{3, 9};
    auto f = [&r = s.b] { return r; };
    std::printf("%d\n", f());
}
