#include <algorithm>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges_find_last
  std::printf("ftm=%ld\n",(long)__cpp_lib_ranges_find_last);
#else
  std::printf("ftm=undef\n");
#endif
  std::vector<int> v{1,2,3,2,1};
  auto a = std::ranges::find_last(v,2);
  auto b = std::ranges::find_last_if(v,[](int x){return x%2==0;});
  auto c = std::ranges::find_last_if_not(v,[](int x){return x==1;});
  std::printf("last2=%d last_even=%d last_not1=%d\n",
    (int)(a.begin()-v.begin()), (int)(b.begin()-v.begin()), (int)(c.begin()-v.begin()));
  std::printf("a_empty=%d a_begin_is_end=%d\n",(int)a.empty(),(int)(a.begin()==a.end()));
  std::vector<int> e;
  auto d = std::ranges::find_last(e,1);
  std::printf("empty=%d begin_eq_end=%d\n",(int)d.empty(),(int)(d.begin()==d.end()));
  // first form (iterators)
  auto f = std::ranges::find_last(v.begin(), v.end(), 1);
  std::printf("iter_form=%d\n",(int)(f.begin()-v.begin()));
  constexpr bool ce=[](){ int x[3]={4,5,4}; auto r=std::ranges::find_last(x,4); return r.begin()-x==2; }();
  std::printf("constexpr=%d\n",(int)ce);
  return 0;
}
