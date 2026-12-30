// P0840R2 Attribute [[no_unique_address]] (C++20)
// [why] Allows a non-static data member to overlap other members / potentially
// use no storage when it is an empty class type (cppreference
// language/attributes/no_unique_address.html).
#include <cstddef>
#include <cstdio>

struct Empty {};
struct Empty2 { int f(); };
struct Holder {
    [[no_unique_address]] Empty e;   // may overlap
    int x;
};
struct Plain {
    Empty e;
    int x;
};
// with a non-empty type the attribute is harmless and still valid
struct Big { int a, b, c; };
struct HolderBig {
    [[no_unique_address]] Big b;
    char c;
};
// on a member function / free function the attribute is allowed but has no effect
struct Stateless {
    [[no_unique_address]] struct Tag {} t;
    int v;
};
// zero-sized-able member of an empty class nested in a template
template <class T>
struct TB {
    [[no_unique_address]] T t;
    int i;
};

int main() {
    std::printf("%zu %zu %zu ", sizeof(Holder), sizeof(Plain), sizeof(TB<Empty>));
    std::printf("%zu ", sizeof(HolderBig));
    std::printf("%d %d\n", (int)(sizeof(Holder) <= sizeof(Plain)), (int)(sizeof(TB<Empty>) <= sizeof(int) + sizeof(Empty)));
    return 0;
}
