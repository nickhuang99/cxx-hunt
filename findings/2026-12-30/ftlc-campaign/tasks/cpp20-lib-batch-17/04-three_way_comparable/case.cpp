// std::three_way_comparable / three_way_comparable_with (P0768R1) — -std=c++20
#include <compare>
#include <concepts>
#include <iostream>
#include <string>
struct Good {
  int v;
  auto operator<=>(const Good&) const = default;
};
struct OnlyStrong {
  int v;
  std::strong_ordering operator<=>(const OnlyStrong& o) const { return v <=> o.v; }
  bool operator==(const OnlyStrong& o) const { return v == o.v; }
};
struct Weak {
  int v;
  std::weak_ordering operator<=>(const Weak& o) const { return v <=> o.v; }
  bool operator==(const Weak& o) const { return v == o.v; }
};
struct Partial {
  double v;
  std::partial_ordering operator<=>(const Partial& o) const { return v <=> o.v; }
  bool operator==(const Partial& o) const { return v == o.v; }
};
struct EqOnly {
  int v;
  bool operator==(const EqOnly& o) const { return v == o.v; }
};
struct NoSpaceship {
  int v;
  bool operator<(const NoSpaceship& o) const { return v < o.v; }
};
struct Mixed {
  int v;
  std::strong_ordering operator<=>(const Mixed&) const = default;
  bool operator==(const Mixed&) const = default;
  operator int() const { return v; }  // gives common_reference<const Mixed&, const int&> = int
  bool operator==(int x) const { return v == x; }
  std::strong_ordering operator<=>(int x) const { return v <=> x; }
};
static_assert(std::three_way_comparable<Good>);
static_assert(std::three_way_comparable<OnlyStrong>);
static_assert(!std::three_way_comparable<EqOnly>);   // == but no <=>
static_assert(std::three_way_comparable<OnlyStrong, std::weak_ordering>); // strong->weak convertible, so modeled with Cat=weak
static_assert(std::three_way_comparable<Weak>);
static_assert(!std::three_way_comparable<Weak, std::strong_ordering>);
static_assert(std::three_way_comparable<Partial>);
static_assert(!std::three_way_comparable<NoSpaceship>);
static_assert(std::three_way_comparable<int>);
static_assert(std::three_way_comparable_with<Mixed, int>);
// Good/OnlyStrong have no common_reference -> not comparable_with
static_assert(!std::three_way_comparable_with<Good, OnlyStrong>);
static_assert(!std::three_way_comparable_with<NoSpaceship, NoSpaceship>);
int main() {
  std::cout << "good=" << std::three_way_comparable<Good>
            << " weak=" << std::three_way_comparable<Weak>
            << " eqonly=" << std::three_way_comparable<EqOnly>
            << " nosp=" << std::three_way_comparable<NoSpaceship>
            << " mixed_int=" << std::three_way_comparable_with<Mixed, int>
            << " good_only=" << std::three_way_comparable_with<Good, OnlyStrong> << "\n";
  // runtime: good comparison still works through the concept
  Good a{1}, b{2};
  std::cout << "cmp=" << (a <=> b < 0) << " " << (b <=> a > 0) << " " << (a == a) << "\n";
  Mixed m{5};
  std::cout << "mixed=" << (m < 6) << (m == 5) << (m > 4) << "\n";
  return 0;
}
