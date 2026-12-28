// [cmp.concept] three_way_comparable<T, Cat> matrix on two compilers.
#include <compare>
#include <iostream>
#include <type_traits>

struct SStrong { int v; std::strong_ordering operator<=>(const SStrong& o) const { return v <=> o.v; }
                 bool operator==(const SStrong& o) const { return v == o.v; } };
struct SWeak   { int v; std::weak_ordering   operator<=>(const SWeak& o) const   { return v <=> o.v; }
                 bool operator==(const SWeak& o) const   { return v == o.v; } };
struct SPart   { int v; std::partial_ordering operator<=>(const SPart& o) const  { return v <=> o.v; }
                 bool operator==(const SPart& o) const   { return v == o.v; } };
struct SBool   { int v; bool operator<=>(const SBool& o) const { return v < o.v; }
                 bool operator==(const SBool& o) const { return v == o.v; } };
struct SInt    { int v; int operator<=>(const SInt& o) const { return v - o.v; }
                 bool operator==(const SInt& o) const { return v == o.v; } };
struct SStrongNoEq { int v; std::strong_ordering operator<=>(const SStrongNoEq& o) const { return v <=> o.v; } };

template<class T>
void row(const char* n) {
    std::cout << n
        << " partial=" << std::three_way_comparable<T>
        << " weak=" << std::three_way_comparable<T, std::weak_ordering>
        << " strong=" << std::three_way_comparable<T, std::strong_ordering>
        << " part_explicit=" << std::three_way_comparable<T, std::partial_ordering>
        << '\n';
}
int main() {
    std::cout << std::boolalpha;
    row<SStrong>("SStrong ");
    row<SWeak>  ("SWeak   ");
    row<SPart>  ("SPart   ");
    row<SBool>  ("SBool   ");
    row<SInt>   ("SInt    ");
    row<SStrongNoEq>("SStrongNoEq");
}
