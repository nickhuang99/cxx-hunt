// ranges/view_interface — CRTP base supplying empty / operator bool / front / back / operator[] / data / size
#include <ranges>
#include <concepts>
#include <cstddef>
#include <cstdio>
struct Span : std::ranges::view_interface<Span> {
  const int* p = nullptr; std::size_t n = 0;
  Span() = default;
  Span(const int* q, std::size_t k) : p(q), n(k) {}
  const int* begin() const { return p; }
  const int* end() const { return p + n; }
  const int* data() const { return p; }
  std::size_t size() const { return n; }
  const int& front() const { return p[0]; }
  const int& back() const { return p[n - 1]; }
  const int& operator[](std::size_t i) const { return p[i]; }
};
int main() {
  static_assert(std::ranges::view<Span>);
  static_assert(std::ranges::random_access_range<Span>);
  static_assert(std::ranges::sized_range<Span>);
  static_assert(std::ranges::contiguous_range<Span>);
  const int a[] = {3, 1, 4, 1, 5};
  Span s{a, 5}, e{};
  std::printf("size=%zu empty=%d bool=%d emptyview=%d %d front=%d back=%d idx=%d dataok=%d\n",
              s.size(), (int)s.empty(), (int)bool(s), (int)e.empty(), (int)!e,
              s.front(), s.back(), s[2], (int)(s.data() == a));
  return (s.size() == 5 && !s.empty() && e.empty() && s[2] == 4 && *std::ranges::begin(s) == 3) ? 0 : 1;
}
