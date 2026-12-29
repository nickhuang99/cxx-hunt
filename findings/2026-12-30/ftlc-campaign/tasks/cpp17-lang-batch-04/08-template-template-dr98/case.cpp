// FTLC C++17 language batch-04 · 08 DR98 template-template argument matching (P0522R0, [temp.arg.template])
// Why: a template template-argument A is now matched against parameter P by partial ordering
//      ("P is at least as specialized as A") instead of exact parameter correspondence, so a
//      template with defaulted extra params or with a parameter pack matches a <class> parameter.
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html
//               "Template template arguments" — X<A> X<B> X<C> "OK after P0522R0 / Error earlier: not an exact match"
// NOTE: cppreference says clang disables P0522 by default (flag -frelaxed-template-template-args);
//       the 3-way evidence records what each compiler does in -std=c++17.
#include <cstdio>
#include <type_traits>

template <class T> class A { public: static int id() { return 1; } };
template <class T, class U = T> class B { public: static int id() { return 2; } };
template <class... Types> class C { public: static int id() { return 3; } };

template <template <class> class P> class X {
public:
    static int tag() { return 10; }
    static int id() { return P<int>::id(); }
};
template <template <class...> class Q> class Y {
public:
    static int tag() { return 20; }
    static int id() { return Q<int, float>::id(); }  // only valid for packs like C
};

// The DR98 motivation: a template with a defaulted second parameter matches a <class> parameter.
template <template <class> class P> class takes_one {
public:
    static int id() { return P<int>::id() * 100; }
};

// P0522R0 non-type case, also from cppreference: template <auto> parameter matched by template <int>
template <auto n> class D { public: static int id() { return 4; } };
template <template <int> class R> class Z { public: static int id() { return R<7>::id() * 1000; } };

int main() {
    std::printf("X<A> %d %d\n", X<A>::tag(), X<A>::id());  // OK always
    std::printf("X<B> %d %d\n", X<B>::tag(), X<B>::id());  // OK after P0522R0 (not exact before)
    std::printf("X<C> %d %d\n", X<C>::tag(), X<C>::id());  // OK after P0522R0 (pack matches one)
    std::printf("Y<B> %d %d\n", Y<B>::tag(), Y<B>::id());  // OK (pack param)
    std::printf("Y<C> %d %d\n", Y<C>::tag(), Y<C>::id());  // OK (pack param)
    std::printf("Y<A> %d\n", Y<A>::tag());                 // cppreference Y<A> ya; (no Q<int,float> call)
    static_assert(sizeof(Y<A>) == 1, "Y<A> is a valid instantiation after P0522R0");
    std::printf("takes_one<B> %d\n", takes_one<B>::id());
    std::printf("Z<D> %d\n", Z<D>::id());  // OK after P0522R0: parameter more specialized than argument
    return 0;
}
