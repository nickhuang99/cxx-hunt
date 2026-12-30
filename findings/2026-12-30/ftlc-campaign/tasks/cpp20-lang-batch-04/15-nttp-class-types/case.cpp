// P1907R1 Inconsistencies with non-type template parameters (FTM)*
// Class types as structural NTTPs: literal class with public members is usable as template arg.
#include <cstdio>
struct FixedString {
    char data[4];
    constexpr FixedString(const char (&s)[4]) : data{s[0], s[1], s[2], s[3]} {}
    constexpr bool operator==(const FixedString&) const = default;
};
template<FixedString S> struct Tag { static constexpr char first = S.data[0]; };
template<auto V> struct AutoTag { static constexpr auto value = V; };
int main() {
    Tag<FixedString("abc")> t;
    AutoTag<42> a;
    printf("%c %d\n", t.first, a.value);
    return 0;
}
