// P2445R1 std::forward_like
#include <utility>
#include <string>
#include <cstdio>
struct Holder { std::string s = "data"; };
template<class T> auto mem(T&& t) -> decltype(std::forward_like<T>(t.s)) { return std::forward_like<T>(t.s); }
int main(){
  Holder h;
  auto&& a = mem(h);                 // lvalue
  static_assert(std::is_lvalue_reference_v<decltype(a)>);
  auto&& b = mem(std::move(h));      // rvalue
  static_assert(std::is_rvalue_reference_v<decltype(b)>);
  std::string moved = std::move(b);
  const Holder ch;
  auto&& c = mem(ch);
  static_assert(std::is_const_v<std::remove_reference_t<decltype(c)>>);
  printf("moved=%s c=%s\n", moved.c_str(), c.c_str());
  return 0;
}
