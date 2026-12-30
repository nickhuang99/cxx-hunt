#include <ranges>
#include <vector>
#include <string>
#include <memory>
#include <iostream>
// owning_view (C++20): views::all on an rvalue non-view range, move-only support, base(), size().
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto ov = std::views::all(std::move(v));
  static_assert(std::same_as<decltype(ov), std::ranges::owning_view<std::vector<int>>>);
  static_assert(!std::ranges::borrowed_range<decltype(ov)>);
  static_assert(std::ranges::sized_range<decltype(ov)>);
  std::cout << "n=" << ov.size() << " first=" << *ov.begin() << " base=" << ov.base().size()
            << " empty=" << ov.empty() << '\n';
  std::cout << "d=" << std::ranges::distance(ov) << '\n';
  // move-only range type (not a view, not copyable) is still a valid owning_view
  struct MoveOnly {
    std::unique_ptr<int[]> p; int n;
    MoveOnly(int n) : p(new int[n]), n(n) { for (int i = 0; i < n; ++i) p[i] = i * 10; }
    MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
    MoveOnly(const MoveOnly&) = delete;
    int* begin() const { return p.get(); }
    int* end() const { return p.get() + n; }
  };
  static_assert(std::ranges::range<MoveOnly>);
  static_assert(!std::ranges::view<MoveOnly>);
  static_assert(!std::copy_constructible<MoveOnly>);
  auto mo = std::views::all(MoveOnly{3});
  static_assert(std::same_as<decltype(mo), std::ranges::owning_view<MoveOnly>>);
  int s = 0; for (int x : mo) s += x;
  std::cout << "mo_sum=" << s << " n=" << mo.size() << '\n';
  // rvalue string
  auto os = std::views::all(std::string("hello"));
  std::cout << os.base() << " reversed=";
  for (auto r = os.end(); r != os.begin();) { --r; std::cout << *r; }
  std::cout << '\n';
}
