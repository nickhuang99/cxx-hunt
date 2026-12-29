// boundary companion: structured bindings of a derived object whose ONLY base holds the members
// C++17 [dcl.struct.bind]/4 (case 3): if E has a base class B and E has no non-static data
// members of its own, the subobjects are B's data members (recursively through single bases).
// The negative side (both E and a base have data members) is ill-formed; see comment at bottom.
#include <cstdio>
#include <type_traits>

struct Base {
    int b;
};
struct Derived : Base {
    // no non-static data members of its own -> binds to Base::b
};
struct NoData {
    // empty base, no data members
};

int main() {
    auto [vb] = Derived{7};
    static_assert(std::is_same<decltype(vb), int>::value, "binding type is Base::b's type");
    std::printf("base %d\n", vb);

    // empty class: [dcl.struct.bind]/3 forbids an empty identifier list (gcc 16.2.0: "empty
    // structured binding declaration"; the identifier list must be non-empty), so it is not used.
    return 0;
}
// Note: `struct D2 : Base { int d; }; auto [x, y] = D2{};` is ill-formed (both the class and
// its base have non-static data members: [dcl.struct.bind]/4 requires that E has no
// non-static data members if it has a base), rejected by gcc 16.2.0 and clang 23.1.7.
