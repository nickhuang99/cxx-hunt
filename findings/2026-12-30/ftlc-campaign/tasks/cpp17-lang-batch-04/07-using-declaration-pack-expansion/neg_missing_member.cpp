// negative companion: using-declaration pack expansion requires every pack element to have the name.
// C++17 [namespace.udecl]/ [temp.variadic]: expansion of `using Ts::f...;` is ill-formed if a
// pack element has no member named f.
// Expected: compile error on all three compilers.
struct HasF { int f() { return 1; } };
struct NoF { int g() { return 2; } };

template <class... Ts>
struct Both : Ts... {
    using Ts::f...;
};

int main() {
    Both<HasF, NoF> b;
    return b.f();
}
