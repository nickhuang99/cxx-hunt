// cpp23-lib-batch-19 / view_interface::empty
// page: ranges/view interface/empty | C++23 | paper: P0896R4/LWG3715
#include <array>
#include <ranges>
#include <cstdio>
#include <string>
struct SinglePass {
  const int* p{}; long n{};
  struct It {
    using value_type = int; using difference_type = long;
    using iterator_concept = std::input_iterator_tag;
    const int* p{};
    int operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    void operator++(int) { ++p; }
    bool operator==(const It& o) const = default;
  };
  struct Sent { const int* e{}; };
  friend bool operator==(const It& i, Sent s) { return i.p == s.e; }
  friend long operator-(const It& i, Sent s) { return s.e - i.p; }
  friend long operator-(Sent s, const It& i) { return s.e - i.p; }
  static_assert(!std::ranges::forward_range<SinglePass>);
};
struct S : std::ranges::view_interface<S> {
  long n{};
  const int* p{};
  constexpr S(long k, const int* q = nullptr) : n(k), p(q) {}
  auto begin() const { return SinglePass::It{p}; }
  auto end() const { return SinglePass::Sent{p + n}; }
  long size() const { return n; }
};
int main(){
  constexpr std::array a{0,1,2,3,4};
  static_assert(!std::ranges::single_view(a).empty());
  static_assert((a | std::views::take(0)).empty());
  static_assert(!(a | std::views::take(5)).empty());
  static_assert((a | std::views::drop(5)).empty());
  static_assert(!(a | std::views::drop(3)).empty());
  static_assert(std::views::iota(0,0).empty());
  static_assert(!std::views::iota(0).empty());
  // sized_range-only (non-forward) view => LWG 3715 path
  static_assert(!std::ranges::forward_range<S>);
  static_assert(std::ranges::sized_range<S>);
  const int arr[3] = {1,2,3};
  S z{0, arr}, nz{3, arr};
  std::printf("sized_only_empty=%d nonempty=%d ", (int)z.empty(), (int)nz.empty());
  std::printf("cppref=ok empty_vec=%d empty_view=%d\n", (int)(std::string("").empty()), (int)std::views::empty<int>.empty());
  return 0;
}
