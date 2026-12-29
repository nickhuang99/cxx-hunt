// FTLC C++17 language batch-04 · 07 Pack expansions in using-declarations (P0195R2, [namespace.udecl])
// Why: expose overloaded members of a variadic set of bases without recursion:
//        template <class... Ts> struct Overloader : Ts... { using Ts::operator()...; };
//      and allow a comma-separated using-declarator-list (using A::f, A::g;).
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/using_declaration.html
//               "Pack expansions in using-declarations" (since C++17)
#include <cstdio>
#include <type_traits>

#if !defined(__cpp_variadic_using) || __cpp_variadic_using < 201611L
#error "__cpp_variadic_using (201611L) missing"
#endif

// 1) cppreference's Overloader example: pack-expand operator() from variadic bases.
template <class... Ts>
struct Overloader : Ts... {
    using Ts::operator()...;  // exposes operator() from every base
};

template <class... Ts>
Overloader<Ts...> make_overloader(Ts... ts) {
    return Overloader<Ts...>{ts...};
}

// 2) pack expansion in a using-declaration for ordinary overloaded members: each base
//    contributes value(...) with a distinct parameter type, so the pack-expanded
//    using-declaration forms one overload set.
struct B1 { int value(int) const { return 1; } };
struct B2 { int value(double) const { return 2; } };
struct B3 { int value(const char*) const { return 3; } };

template <class... Bases>
struct Gather : Bases... {
    using Bases::value...;
};

// 3) comma-separated using-declarator-list (same paper: grammar change since C++17)
struct Two {
    int a() const { return 10; }
    int b() const { return 20; }
};
struct UseTwo : Two {
    using Two::a, Two::b;
};
struct Shadow : Two {
    int a() const { return 99; }
    using Two::a, Two::b;  // using-declaration re-exposes base a
};

// 4) pack expansion with a dependent pack of bases that each declare f()
struct HasF { int f() { return 5; } };
template <class... Ts>
struct Both : Ts... {
    using Ts::f...;
};

int main() {
    auto o = make_overloader([](auto const& a) { return a; },
                             [](double f) { return (int)(f * 2.0); });
    int from_int = o(5);
    int from_double = o(2.5);
    std::printf("overloader %d %d\n", from_int, from_double);

    Gather<B1, B2, B3> g;
    std::printf("gather %d %d %d\n", g.value(1), g.value(2.5), g.value("x"));

    UseTwo u;
    std::printf("use_two %d %d\n", u.a(), u.b());
    Shadow s;
    std::printf("shadow %d %d\n", s.a(), s.b());

    Both<HasF> bf;
    std::printf("both %d\n", bf.f());
    return 0;
}
