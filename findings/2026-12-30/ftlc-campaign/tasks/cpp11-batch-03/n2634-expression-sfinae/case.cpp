#include <cstdio>
#include <type_traits>
#include <string>
template<class T> auto h(T& t, int) -> decltype(t.foo(), int()) { return 1; }
template<class T> int h(T&, long) { return 0; }
struct Has { int foo() { return 5; } };
struct No { int bar() { return 6; } };
template<class T> auto has_size(T const& c, int) -> decltype(c.size(), bool()) { return true; }
template<class T> bool has_size(T const&, long) { return false; }
template<class T> auto deref(T const& p, int) -> decltype(*p, bool()) { return true; }
template<class T> bool deref(T const&, long) { return false; }
int main(){
  Has a; No b;
  printf("h=%d,%d\n", h(a,0), h(b,0));
  printf("size=%d,%d\n", (int)has_size(std::string("abc"),0), (int)has_size(42,0));
  int v=0; printf("deref=%d,%d\n", (int)deref(&v,0), (int)deref(v,0));
  return 0;
}
