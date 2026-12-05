#include <cstdio>
// 若两处 decltype(+[]{}) 在编译器内部是不同类型，
// 那么下面两个特化就应当是"不同"的特化，可以被同时选中/都匹配。
template<class T> struct Tag { static const char* name(){ return "primary"; } };
using L = decltype(+[]{});
template<> struct Tag<L> { static const char* name(){ return "L-specialization"; } };

template<class T> struct A { static const char* who(){ return Tag<T>::name(); } };

// out-of-line 特化成员，参数里再写一次同样表达式
template<class T> struct B { static const char* f(const T&){ return "generic"; } };
template<> const char* B<decltype(+[]{})>::f(const decltype(+[]{})&){ return "special"; }

int main(){
  std::printf("A<L>       = %s\n", A<L>::who());
  std::printf("B<L>(0)    = %s\n", B<L>::f({}));
  std::printf("B<decltype>= %s\n", B<decltype(+[]{})>::f({}));
  return 0;
}
