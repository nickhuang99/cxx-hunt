struct W {
    int v = 0;
};
struct S {
    // No bug if this 'constexpr' is removed.
    constexpr S(W* p) : seen(p->v) { p->v = 42; }
    int seen;
};
struct F {
    W w;
    S s{&w};
};

int main() {
    // static_assert(F{}.s.seen == 0); // fails on GCC
    return F{}.s.seen; // 42 on GCC, 0 on Clang
}
