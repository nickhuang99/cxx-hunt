// P0604R0 std::is_invocable / is_invocable_r / invoke_result (C++17 variant)
#include <type_traits>
#include <cstdio>
#include <functional>
#include <string>
int f(int x) { return x + 1; }
std::string g(const std::string& s) { return s + "!"; }
struct F { int operator()(int a, int b) const { return a*b; } };
static_assert(std::is_invocable<F, int, int>::value, "F");
static_assert(!std::is_invocable<F, int>::value, "F arity");
static_assert(std::is_invocable_r<int, F, int, int>::value, "F r");
static_assert(!std::is_invocable_r<std::string, F, int, int>::value, "F bad r");
static_assert(std::is_same<typename std::invoke_result<F, int, int>::type, int>::value, "invoke_result F");
static_assert(std::is_same<typename std::invoke_result<decltype(f), int>::type, int>::value, "invoke_result f");
static_assert(std::is_invocable<decltype(&F::operator()), const F&, int, int>::value, "member ptr");
int main(){
  F fn;
  std::printf("f=%d g=%s mult=%d\n", f(3), g("ok").c_str(), fn(6,7));
  std::printf("inv=%d\n", std::invoke(fn, 3, 4));
  return 0;
}
