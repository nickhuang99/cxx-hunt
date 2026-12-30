struct A {
    int* d;
    bool ok;
    constexpr A(int* d_, bool o) : d(d_), ok(o) {}
    constexpr ~A() { ++*d; }
    constexpr operator bool() const { return ok; }
};
constexpr int f() {
    int d = 0;
    while (A x{&d, false}) {
    }
    return d;
}
static_assert(f() == 1);
