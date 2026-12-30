// P1186R3 Synthesizing Three-way comparison for specified comparison category (DR20)
// A defaulted <=> may declare an explicit comparison-category return type (strong/weak/partial);
// <=> then compares members with that category. [class.spaceship], cppreference
// language/default_comparisons.html ("Synthesizing three-way comparison").
#include <cstdio>
#include <compare>
struct Strong {
    int v;
    bool operator==(const Strong& o) const { return v == o.v; }
    bool operator<(const Strong& o) const { return v < o.v; }
    std::strong_ordering operator<=>(const Strong&) const = default;   // specified category
};
struct Weak {
    int v;
    bool operator==(const Weak& o) const { return v == o.v; }
    bool operator<(const Weak& o) const { return v < o.v; }
    std::weak_ordering operator<=>(const Weak&) const = default;
};
struct Part {
    double v;
    bool operator==(const Part& o) const { return v == o.v; }
    bool operator<(const Part& o) const { return v < o.v; }
    std::partial_ordering operator<=>(const Part&) const = default;
};
int main() {
    Strong s1{1}, s2{2};
    Weak w1{1}, w2{2};
    Part p1{1.0}, p2{2.0};
    auto cs = (s1 <=> s2);
    auto cw = (w1 <=> w2);
    auto cp = (p1 <=> p2);
    printf("%d %d %d %d %d %d\n",
           cs < 0, (s1 > s2), (s1 <= s2),
           cw < 0, (w1 < w2), (cp < 0));
    return 0;
}
