#include <iterator>
#include <ranges>
#include <vector>
// P2609R3 (DR20): Relaxing Ranges Just A Smidge — indirectly_unary_invocable<print, projected<..., wrap>>
// where wrap projects into a move-only rvalue type (cppreference example)
struct IntWrapper { int i; explicit IntWrapper(int v): i(v) {} IntWrapper(const IntWrapper&) = delete; IntWrapper(IntWrapper&&) = default; };
int main(){
  std::vector<int> ints{1,2,3};
  auto print = [](IntWrapper w){ (void)w.i; };
  auto wrap = [](int i){ return IntWrapper{i}; };
  using Proj = std::projected<decltype(ints.begin()), decltype(wrap)>;
  static_assert(std::indirectly_unary_invocable<decltype(print), Proj>);
}
