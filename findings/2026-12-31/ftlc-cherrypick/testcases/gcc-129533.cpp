struct B {
    int* d;
    bool ok;
    constexpr B(int* d_, bool o) : d(d_), ok(o) {}
    constexpr ~B() { ++*d; }
    constexpr operator bool() const { return ok; }
};
constexpr int f(int& d) {
    while (B b{&d, true}) {
        return 0;
    }
    return -1;
}
constexpr int g() {
    int d = 0;
    int r = f(d);
    return d * 10 + r;
}
static_assert(g() == 10);
// g++-16: "(0 == 10)"; g++-15, clang 14–23: OK

int main() {}
