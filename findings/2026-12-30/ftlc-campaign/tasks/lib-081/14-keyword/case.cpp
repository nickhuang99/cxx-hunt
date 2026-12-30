// keyword — C++11 keywords: static_assert, nullptr, decltype, auto, constexpr, noexcept, alignof, thread_local
#include <cstdio>
#include <type_traits>
static_assert(sizeof(int)>=2, "int at least 2 bytes");
constexpr int sq(int x){ return x*x; }
int main(){
  static_assert(sq(4)==16, "constexpr");
  int x=3; decltype(x) y=4; auto z=x+y;
  int* p=nullptr;
  static thread_local int tl=7;
  std::printf("z=%d null=%d ce=%d al=%zu tl=%d\n", z, p==nullptr, sq(3), alignof(double), tl);
  std::printf("noexcept=%d typeof=%d\n", (int)noexcept(sq(1)), (int)std::is_same<decltype(x),int>::value);
  return 0;
}
