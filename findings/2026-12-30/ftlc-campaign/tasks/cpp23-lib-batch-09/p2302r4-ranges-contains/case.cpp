#include <algorithm>
#include <vector>
#include <string_view>
#include <ranges>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges_contains
  std::printf("ftm=%ld\n",(long)__cpp_lib_ranges_contains);
#else
  std::printf("ftm=undef\n");
#endif
  std::vector<int> v{1,2,3,4,2};
  std::printf("c3=%d c9=%d c0=%d\n",(int)std::ranges::contains(v,3),(int)std::ranges::contains(v,9),(int)std::ranges::contains(v,0));
  int needle[]{2,3};
  std::printf("sub23=%d sub32=%d emptysub=%d\n",
    (int)std::ranges::contains_subrange(v,needle),
    (int)std::ranges::contains_subrange(v,std::vector<int>{3,2}),
    (int)std::ranges::contains_subrange(v,std::vector<int>{}));
  std::printf("sub_whole=%d sub_longer=%d\n",
    (int)std::ranges::contains_subrange(v,v),
    (int)std::ranges::contains_subrange(v,std::vector<int>{1,2,3,4,2,5}));
  std::string_view sv="hello";
  std::printf("sv_l=%d sv_z=%d\n",(int)std::ranges::contains(sv,'l'),(int)std::ranges::contains(sv,'z'));
  // projection
  struct P{int k;};
  std::vector<P> ps{{1},{2}};
  std::printf("proj=%d\n",(int)std::ranges::contains(ps,2,&P::k));
  constexpr bool ce = std::ranges::contains(std::vector<int>{5,6},6);
  std::printf("constexpr=%d\n",(int)ce);
  return 0;
}
