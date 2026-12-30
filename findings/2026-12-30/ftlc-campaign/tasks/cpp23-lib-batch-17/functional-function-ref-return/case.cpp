// cpp23-lib-batch-17 / std::function reference-returning callable (P2255R2 [func.wrap.func.con] utility/functional/function C++23 note)
#include <functional>
#include <type_traits>
#include <cstdio>
int g = 5;
int& getg() { return g; }
struct RefHolder { static int x; int& operator()() const { return x; } int& get() { return x; } };
int RefHolder::x = 9;
int main() {
  std::function<int&()> a = getg;                        // function returning int&: OK
  std::function<const int&()> b = [i = 52]() -> const int& { return i; }; // OK (returns ref to its own member)
  std::function<int&()> d = RefHolder{};                 // function object returning int&
  RefHolder rh;
  std::function<int&(RefHolder&)> c = &RefHolder::get;   // pointer to member function returning int&
  a() = 11;
  d() = 20;
  c(rh) = 8;
  std::printf("g=%d x=%d b=%d rh=%d\n", g, RefHolder::x, b(), rh.x);
  // P2255R2 C++23: std::function<const int&()> from a prvalue-returning callable is ill-formed (trait check)
  auto prvalue = [] { return 42; };
  std::printf("prvalue_rejected=%d\n",
    (int)!std::is_constructible_v<std::function<const int&()>, decltype(prvalue)>);
}
