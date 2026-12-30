#include <ranges>
#include <concepts>
#include <cstdio>
namespace N {
struct S { int v; };
struct Proj { int operator()(const S& s) const { return s.v; } };
// ADL hazard: free functions named iter_value_t / iter_reference_t / iter_rvalue_reference_t
// in S's associated namespace. P2538R1 makes projected ADL-proof (u-type alias).
void iter_value_t(S);
void iter_reference_t(S);
void iter_rvalue_reference_t(S);
}
int main(){
  // std::projected<S*, Proj> must compute value_type = int (via Proj on S),
  // NOT be hijacked by the ADL-found N::iter_value_t(S).
  using P = std::projected<N::S*, N::Proj>;
  static_assert(std::same_as<P::value_type, int>);
  static_assert(std::indirectly_readable<P>);
  N::S arr[3]{{1},{2},{3}};
  auto it = std::ranges::find(arr, 3, N::Proj{});
  std::printf("found=%d\n", it->v);
}
