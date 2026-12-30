auto f() {
    struct A {
        A();
        void g();
    };
    return A{};
}

using A = decltype(f());

A::A() = default;
void A::g() {}
