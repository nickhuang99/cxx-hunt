#include <compare>
#include <iostream>
#include <string>

// Length-only comparison: two names of the same length compare equivalent even
// though the strings differ, so equality does not imply substitutability -> weak.
struct Name
{
    std::string s;
    std::weak_ordering operator<=>(const Name& o) const { return s.size() <=> o.s.size(); }
    bool operator==(const Name& o) const { return s.size() == o.s.size(); }
};

// A plain int wrapper: strong ordering.
struct Id
{
    int v;
    std::strong_ordering operator<=>(const Id&) const = default;
};

// A type with no <=> at all.
struct Opaque { int v; };

int main()
{
    // three_way_comparable<T, Cat> is a CONSTRAINT on the category, not a hint:
    // a weakly ordered type does NOT satisfy three_way_comparable<T, strong_ordering>.
    static_assert(std::three_way_comparable<Id>);
    static_assert(std::three_way_comparable<Id, std::strong_ordering>);
    static_assert(std::three_way_comparable<Name>);
    static_assert(std::three_way_comparable<Name, std::weak_ordering>);
    static_assert(!std::three_way_comparable<Name, std::strong_ordering>);

    // No <=>: not comparable at all (a compiler error, not a silent false).
    static_assert(!std::three_way_comparable<Opaque>);

    Name short_name{"ab"}, long_name{"xyzw"};
    std::cout << std::boolalpha
              << "short_name < long_name : " << (short_name < long_name) << '\n';
}
