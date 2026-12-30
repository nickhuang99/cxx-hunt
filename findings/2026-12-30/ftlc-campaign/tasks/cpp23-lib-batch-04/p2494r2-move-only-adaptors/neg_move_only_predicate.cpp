#include <ranges>
#include <vector>
#include <memory>
#include <cstdio>
// boundary: filter_view's Pred must satisfy indirect_unary_predicate (copy_constructible per [iterator.indirectcallable]);
// a move-only predicate is ill-formed.
int main(){
  std::vector<int> v{1,2,3,4};
  auto pred = [p=std::make_unique<int>(2)](int x){ return x > *p; };
  std::ranges::filter_view fv{v, std::move(pred)};
  int s=0; for (int x : fv) s+=x; std::printf("%d\n", s);
}
