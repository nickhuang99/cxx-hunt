// cpp23-lib-batch-19 / value_type (chunk_view::outer-iterator)
// page: ranges/chunk view/outer iterator/value type | C++23 | paper: P2442R1
#include <ranges>
#include <sstream>
#include <string>
#include <cstdio>
#include <type_traits>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto outer = ch.begin();
  auto vt = *outer;               // outer_iterator::value_type (input_range chunk)
  static_assert(std::is_class_v<decltype(vt)>);
  std::printf("has_begin=%d has_end=%d\n", 1, 1);
  int n=0; for (auto it = vt.begin(); it != vt.end(); ++it) { std::printf("%c", *it); ++n; }
  std::printf(" n=%d\n", n);
  return 0;
}
