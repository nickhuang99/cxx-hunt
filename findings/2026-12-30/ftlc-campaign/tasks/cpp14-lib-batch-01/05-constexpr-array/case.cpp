// N3470 — constexpr for <array> (C++14): the CONST member functions (operator[] const, at()
// const, front/back const, data() const, begin/end const) and get<I> become constexpr so a
// constexpr std::array can be read in constant expressions.
#include <array>
#include <cstdio>

constexpr std::array<int, 4> a = {{10, 20, 30, 40}};
static_assert(a[0] == 10 && a[1] == 20 && a[2] == 30 && a[3] == 40, "constexpr operator[] const");
static_assert(a.front() == 10 && a.back() == 40, "constexpr front/back const");
static_assert(a.size() == 4 && !a.empty(), "constexpr size/empty");
static_assert(a.at(2) == 30, "constexpr at() const");
static_assert(std::get<1>(a) == 20 && std::get<3>(a) == 40, "constexpr get<I>");
static_assert(a.max_size() == 4, "constexpr max_size()");

// reading through a constexpr function (const accessors only — the non-const ones are C++17)
constexpr int read_sum() {
  std::array<int, 4> x = {{1, 2, 3, 4}};
  const std::array<int, 4>& c = x;
  return c[0] + c[1] + c[2] + c[3] + c.front() + c.back();
}
static_assert(read_sum() == 10 + 1 + 4, "constexpr read through const accessors");

constexpr std::array<int, 0> z = {{}};
static_assert(z.empty() && z.size() == 0, "empty constexpr array");

// tuple_size / tuple_element on std::array (also constexpr)
static_assert(std::tuple_size<std::array<int, 4>>::value == 4, "tuple_size<array>");
static_assert(std::is_same<std::tuple_element<1, std::array<int, 4>>::type, int>::value, "tuple_element<array>");

int main() {
  std::array<int, 4> b = a;
  b.back() = 9;  // runtime mutation of a non-const array
  std::printf("%d %d %d %d %zu %d\n", a[0], a.back(), b.back(), a.at(3), a.size(), read_sum());
  return 0;
}
