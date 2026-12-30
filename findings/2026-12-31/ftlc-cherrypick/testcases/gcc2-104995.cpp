template<auto F>
void func() {
    auto lambda = [&](auto&& s) { F(s); };
    lambda(0);
}

struct S {
    void f() { func<S::g>(); }

private:
    static void g(int) {}
};
