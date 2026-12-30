#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// indirect_result_t<F, Is...> = invoke_result_t<F, iter_reference_t<Is>...>.
struct Fn {
  long operator()(const int&) { return 0; }
  int operator()(int&&) { return 0; }
  short operator()(int, int) const { return 0; }
  int& operator()(const float) { static int x; return x; }
  void operator()(int[8]) {}
};
struct NoInv { int x; };
template<class F,class... I> concept has_irt = requires { typename std::indirect_result_t<F, I...>; };
int main(){
  std::printf("cint=%d mv=%d cfn=%d cfloat=%d pp=%d noptr=%d noinv=%d\n",
    (int)std::is_same_v<std::indirect_result_t<Fn, const int*>, long>,
    (int)std::is_same_v<std::indirect_result_t<Fn, std::move_iterator<int*>>, int>,
    (int)std::is_same_v<std::indirect_result_t<const Fn, int*, int*>, short>,
    (int)std::is_same_v<std::indirect_result_t<Fn, float*>, int&>,
    (int)std::is_same_v<std::indirect_result_t<Fn, int**>, void>,
    (int)has_irt<std::identity, const int*>,
    (int)has_irt<NoInv, int*>);
  static_assert(std::is_same_v<std::indirect_result_t<Fn, const int*>, long>);
  static_assert(std::is_same_v<std::indirect_result_t<Fn, std::move_iterator<int*>>, int>);
  return 0;
}
