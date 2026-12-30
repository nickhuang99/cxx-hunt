// chunk_view over an input-only range: outer-iterator compares against default_sentinel / models sentinel_for
// [range.chunk.outer.iter] operator==(const outer-iterator&, default_sentinel_t)
#include <ranges>
#include <sstream>
#include <iterator>
int main() {
  auto s = std::istringstream{"ABC"};
  auto c = std::ranges::istream_view<char>(s) | std::views::chunk(2);
  auto it = c.begin();
  return it != std::default_sentinel;
}
