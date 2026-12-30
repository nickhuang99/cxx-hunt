// DUPLICATE of lib-084/02-utility-functional-placeholders (same page 'utility/functional/placeholders', re-run in this batch)

// utility/functional/placeholders — std::placeholders::_1.._N with std::bind (C++11 [bind.placeholders])
#include <functional>
#include <cstdio>
using namespace std::placeholders;
static int add3(int a,int b,int c){ return a*100+b*10+c; }
int main(){
  auto f=std::bind(add3, _2, 1, _1);
  std::printf("f=%d\n", f(7,3));
  auto g=std::bind(add3, _1, _1, _1);
  std::printf("g=%d\n", g(4));
  std::printf("btype=%d\n", (int)sizeof(_1)>0);
  return 0;
}
