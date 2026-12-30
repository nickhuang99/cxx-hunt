#include <algorithm>
#include <vector>
#include <ranges>
#include <numeric>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges_iota
  std::printf("ftm=%ld\n",(long)__cpp_lib_ranges_iota);
#else
  std::printf("ftm=undef\n");
#endif
  std::vector<int> v(5,0);
  auto r = std::ranges::iota(v, 10);
  std::printf("out_end=%d val=%d v=", (int)(r.out==v.end()), r.value);
  for(int x:v) std::printf("%d,",x);
  std::printf("\n");
  // subrange + sentinel form: fill only part
  std::vector<int> w(6,0);
  auto r2 = std::ranges::iota(w.begin(), w.begin()+3, 1);
  std::printf("r2_val=%d r2_off=%d w=", r2.value, (int)(r2.out-w.begin()));
  for(int x:w) std::printf("%d,",x);
  std::printf("\n");
  // empty range: out==first, value unchanged
  std::vector<int> e;
  auto r3 = std::ranges::iota(e, 7);
  std::printf("empty_out_end=%d val=%d\n", (int)(r3.out==e.end()), r3.value);
  // constexpr
  constexpr bool c = []{ int a[3]={0,0,0}; auto rr=std::ranges::iota(a,1); return rr.value==4 && a[2]==3; }();
  std::printf("constexpr=%d\n",(int)c);
  return 0;
}
