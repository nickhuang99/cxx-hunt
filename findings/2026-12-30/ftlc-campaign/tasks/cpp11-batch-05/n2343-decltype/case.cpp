// N2343/N3276 decltype (C++11): decltype for id-expressions keeps reference & cv quantifiers
// ([dcl.type.simple]: decltype(e) for an unparenthesized id-expression or class member access
// names the declared type; for other lvalue expressions it is T&; for xvalues T&&; for
// prvalues it is T). Plus decltype in trailing-return-type (N3276: SFINAE-able).
#include <cstdio>
#include <type_traits>
#include <utility>
int gi = 7;
int& lref() { return gi; }
int prvalue() { return 5; }
int&& xref() { return 9; }
template<class T> auto add(T a, T b) -> decltype(a + b) { return a + b; }
template<class T> void probe(T t, int) {  // SFINAE probe that decltype is not evaluated
    typedef decltype(t.foo()) R;
    static_assert(sizeof(R) > 0, "dependent decltype not instantiated in SFINAE discard");
}
int main() {
    const int ci = 3;
    int arr[4] = {1,2,3,4};
    static_assert(std::is_same<decltype(gi), int>::value, "decltype(gi) = int");
    static_assert(std::is_same<decltype((gi)), int&>::value, "decltype((gi)) = int&");
    static_assert(std::is_same<decltype(ci), const int>::value, "decltype(ci) = const int");
    static_assert(std::is_same<decltype((ci)), const int&>::value, "decltype((ci)) = const int&");
    static_assert(std::is_same<decltype(lref()), int&>::value, "lref int&");
    static_assert(std::is_same<decltype(prvalue()), int>::value, "prvalue int");
    static_assert(std::is_same<decltype(xref()), int&&>::value, "xref int&&");
    static_assert(std::is_same<decltype(arr), int[4]>::value, "arr array type");
    static_assert(std::is_same<decltype(arr[0]), int&>::value, "arr[0] int&");
    static_assert(std::is_same<decltype(std::move(gi)), int&&>::value, "move(gi) int&&");
    static_assert(std::is_same<decltype(add(1, 2)), int>::value, "add<int> int");
    static_assert(std::is_same<decltype(add(1.5, 2.5)), double>::value, "add double");
    decltype(gi) copy = gi;  // decltype usable as a type specifier
    std::printf("%d %d\n", copy, add(3, 4));
    return 0;
}
