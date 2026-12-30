
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <iterator>

// indirectly_unary_invocable: F invocable on value and reference with common_reference_with result
int square(int x) { return x * x; }
struct ValRefDiff {
  int operator()(int) const { return 1; }
  long operator()(const int&) const { return 2; }
};
struct NonInv { };
int main(){
  auto lam = [](int x){ return x + 1; };
  std::printf("fn=%d lam=%d valrefdiff=%d noninv=%d reg_lam=%d reg_valrefdiff=%d\n",
    (int)std::indirectly_unary_invocable<decltype(&square), std::vector<int>::iterator>,
    (int)std::indirectly_unary_invocable<decltype(lam), int*>,
    (int)std::indirectly_unary_invocable<ValRefDiff, int*>,
    (int)std::indirectly_unary_invocable<NonInv, int*>,
    (int)std::indirectly_regular_unary_invocable<decltype(lam), int*>,
    (int)std::indirectly_regular_unary_invocable<ValRefDiff, int*>);
  static_assert(std::indirectly_unary_invocable<decltype(&square), int*>);
  static_assert(!std::indirectly_unary_invocable<NonInv, int*>);
  int x = 5; auto r = std::indirectly_unary_invocable<decltype(lam), int*> ? lam(x) : 0;
  std::printf("res=%d\n", r);
  return 0;
}
