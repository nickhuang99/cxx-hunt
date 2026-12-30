#include <cstdio>
#include <type_traits>
auto f1(int x) -> int { return x*2; }
template<class T, class U> auto add(T a, U b) -> decltype(a+b) { return a+b; }
template<class T> auto tail(T& c) -> decltype(c.back()) { return c.back(); }
// trailing return with dependent static member access
struct X { static int value; using type = int; };
int X::value = 31;
template<class T> auto g() -> typename T::type { return T::value; }
// decltype(auto)-like in C++11: no; test -> void and -> const T*
auto name() -> const char* { return "ok"; }
int main(){
  printf("f1=%d\n", f1(21));
  printf("add=%d d=%g\n", add(1,2), add(1.5,2));
  printf("g=%d\n", g<X>());
  printf("name=%s\n", name());
  printf("same_type=%d\n", (int)std::is_same<decltype(add(1,2)), int>::value);
  return 0;
}
