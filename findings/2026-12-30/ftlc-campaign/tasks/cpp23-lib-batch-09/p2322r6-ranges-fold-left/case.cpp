#include <algorithm>
#include <vector>
#include <string>
#include <functional>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges_fold
  std::printf("ftm=%ld\n",(long)__cpp_lib_ranges_fold);
#else
  std::printf("ftm=undef\n");
#endif
  std::vector<int> v{1,2,3,4};
  auto s = std::ranges::fold_left(v, 0, std::plus{});
  auto s2 = std::ranges::fold_left(v, 100, [](int a,int b){return a+b*2;});
  std::printf("sum=%d lam=%d\n",s,s2);
  // non-commutative order check: fold_left == ((1 - 2) - 3) - 4 = -8
  auto d = std::ranges::fold_left(v, 10, [](int a,int b){return a-b;});
  std::printf("lminus=%d\n",d);
  // empty range returns init
  std::vector<int> e;
  std::printf("empty=%d\n", std::ranges::fold_left(e, 7, std::plus{}));
  // iterator form
  std::printf("iter=%d\n", std::ranges::fold_left(v.begin(),v.end(),1,std::plus{}));
  // different init type
  std::string str = std::ranges::fold_left(v, std::string("s"), [](std::string a,int b){return a+std::to_string(b);});
  std::printf("str=%s\n", str.c_str());
  constexpr int ce = std::ranges::fold_left(std::vector<int>{1,2,3}, 0, std::plus{});
  std::printf("constexpr=%d\n", ce);
  return 0;
}
