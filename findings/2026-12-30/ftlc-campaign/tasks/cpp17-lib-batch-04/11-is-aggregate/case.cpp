// LWG2911 std::is_aggregate
#include <type_traits>
#include <cstdio>
struct Agg { int a; double b; };
struct NoCtor { int a; NoCtor() {} };
struct Priv { int a; private: int b; };
struct Virt { int a; virtual void f() {} };
struct Base { int a; };
struct Der : Base {};
struct WithDefault { int a = 1; };
struct Empty {};
union U { int a; double b; };
static_assert(std::is_aggregate<Agg>::value, "Agg");
static_assert(!std::is_aggregate<NoCtor>::value, "NoCtor");
static_assert(!std::is_aggregate<Priv>::value, "Priv");
static_assert(!std::is_aggregate<Virt>::value, "Virt");
static_assert(std::is_aggregate<Der>::value, "Der: public base class is allowed in C++17 aggregates (until C++20)");
static_assert(std::is_aggregate<WithDefault>::value, "WithDefault");
static_assert(std::is_aggregate<Empty>::value, "Empty class is an aggregate in C++17 (no ctor/data/virtual/base)");
int main(){
  std::printf("agg=%d nod=%d empty=%d arr=%d\n",
    (int)std::is_aggregate<Agg>::value, (int)std::is_aggregate<NoCtor>::value,
    (int)std::is_aggregate<Empty>::value, (int)std::is_aggregate<int[]>::value);
  return 0;
}
