#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<std::string> v{"aa", "bb", "cc"};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  auto [i0, s0] = *it;
  std::printf("%ld:%s ", (long)i0, s0.c_str());
  std::get<1>(*it) = "zz";
  std::printf("wrote=%s ", v[0].c_str());
  ++it;
  auto r = *it;
  std::printf("%ld:%s\n", (long)std::get<0>(r), std::get<1>(r).c_str());
  static_assert(std::is_same_v<decltype(*it), std::tuple<std::ptrdiff_t, std::string&>>);
  // const iterate: const-qualified base value
  const auto& cv = v;
  auto cew = std::views::enumerate(cv);
  auto [k, x] = *cew.begin();
  std::printf("const=%ld:%s\n", (long)k, x.c_str());
}
