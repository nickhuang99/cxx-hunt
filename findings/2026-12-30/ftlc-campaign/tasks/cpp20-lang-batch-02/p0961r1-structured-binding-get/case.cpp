// P0961R1 DR17: Relaxing the structured bindings customization point finding rules
// [why] Before the DR, in the tuple-like case (case 2) a member get() of any
// kind disabled the ADL get<>() customization point; after P0961R1 member get
// is used only if lookup finds a function template with a non-type parameter
// (cppreference language/structured_binding.html DR table P0961R1).
#include <cstdio>

// A type whose class hierarchy has a NON-template member get() (like an
// istream-like or smart-pointer-like base), but which provides ADL get<>().
struct BaseWithGet {
    int get() const { return -1; }   // non-template member get
};
struct X : BaseWithGet {
    int payload = 42;
};

template <int N>
int get(const X& x) { return x.payload + N; }

// To get ADL lookup of get<>() we need the non-member in the same namespace.
int main() {
    X x;
    auto [y] = x;          // must use ADL get<0>(x)
    std::printf("%d\n", y);
    return 0;
}
