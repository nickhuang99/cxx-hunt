// utility/functional/ref — std::ref / std::cref / reference_wrapper (C++11 [refwrap])
#include <functional>
#include <cstdio>
static void inc(int& x){ ++x; }
int main(){
  int a=1; auto r=std::ref(a); r.get()=5;
  std::printf("a=%d get=%d\n", a, r.get());
  int b=10; const int cb=7;
  std::printf("cref_const=%d\n", std::cref(cb).get()==7);
  std::function<void()> f=std::bind(inc, std::ref(b));
  f(); f();
  std::printf("b=%d\n", b);
  return 0;
}
