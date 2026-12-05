#include <cstdio>
template<class A, class B> struct Eq { static constexpr bool v = false; };
template<class A> struct Eq<A,A> { static constexpr bool v = true; };

template<class T> struct Probe {
  // 类模板作用域内
  using Inside = decltype(+[]{});
  static constexpr bool same_as_outer = Eq<Inside, decltype(+[]{})>::v;
};
int main(){
  std::printf("inside-template-scope vs outer: %s\n",
              Probe<int>::same_as_outer ? "SAME" : "DIFFERENT");
  std::printf("two outer occurrences: %s\n",
              Eq<decltype(+[]{}), decltype(+[]{})>::v ? "SAME" : "DIFFERENT");
  return 0;
}
