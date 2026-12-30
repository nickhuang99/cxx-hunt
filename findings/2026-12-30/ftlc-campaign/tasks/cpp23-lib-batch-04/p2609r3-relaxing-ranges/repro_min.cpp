#include <concepts>
#include <vector>
// minimal: std::indirectly_unary_invocable<F, projected<It, Fn>> where Fn projects to a move-only rvalue
// (P2609R3: indirect-value-t<projected> = invoke_result_t<Fn&, iter_reference_t<It>>, so invocable<F&, X> and invocable<F&, X> hold;
//  the stale ftlc definition uses iter_value_t<I>& = X& which is not invocable for copy-deleted parameter by value)
struct W { int i; explicit W(int v): i(v) {} W(const W&) = delete; W(W&&) = default; };
int main(){
  std::vector<int> v{1,2,3};
  auto wrap = [](int i){ return W{i}; };
  using Proj = std::projected<std::vector<int>::iterator, decltype(wrap)>;
  auto print = [](W w){ (void)w.i; };
  static_assert(std::indirectly_unary_invocable<decltype(print), Proj>);
}
