// chunk_view::inner-iterator (input base) compares against default_sentinel
// [range.chunk.inner.iter] operator==(const inner-iterator&, default_sentinel_t)
#include <ranges>
#include <sstream>
#include <iterator>
int main() {
  auto s = std::istringstream{"ABC"};
  auto c = std::ranges::istream_view<char>(s) | std::views::chunk(2);
  auto ch = *c.begin();
  return ch.begin() != std::default_sentinel;
}
