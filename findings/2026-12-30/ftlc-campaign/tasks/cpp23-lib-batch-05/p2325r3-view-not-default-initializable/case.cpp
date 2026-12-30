// P2325R3: views do not require default_initializable (non-default-init move-only view used with views::take)
#include <ranges>
#include <cstdio>
struct MoveOnlyView : std::ranges::view_base {
  int* p = nullptr;
  MoveOnlyView() = delete;
  explicit MoveOnlyView(int* q) : p(q) {}
  MoveOnlyView(MoveOnlyView&&) = default;
  MoveOnlyView& operator=(MoveOnlyView&&) = default;
  MoveOnlyView(const MoveOnlyView&) = delete;
  int* begin() const { return p; }
  int* end() const { return p + 2; }
};
static_assert(!std::default_initializable<MoveOnlyView>);
static_assert(std::ranges::view<MoveOnlyView>);
int main(){
  int a[2] = {1,2};
  MoveOnlyView v(a);
  auto t = std::views::take(std::move(v), 1);
  int s = 0; for (int x : t) s += x;
  auto f = std::views::iota(1, 4) | std::views::filter([](int x){ return x % 2; });
  int k = 0; for (int x : f) k += x;
  printf("s=%d k=%d\n", s, k);
}
