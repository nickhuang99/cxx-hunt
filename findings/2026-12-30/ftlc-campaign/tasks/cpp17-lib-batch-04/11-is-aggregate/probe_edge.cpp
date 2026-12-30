// edge probe: is_aggregate on tricky types
#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { int x; private: int y; };
struct C { int x; virtual void f(); };
struct D { int x; D() = default; };
struct E { int x; E(int v) : x(v) {} };
enum En { e1 };
struct F { En e; };
union U { int i; double d; };
struct G { int x; protected: int y; };
struct H { int x; ~H() {} };
static_assert(std::is_aggregate<A>::value);
static_assert(!std::is_aggregate<B>::value);
static_assert(!std::is_aggregate<C>::value);
static_assert(std::is_aggregate<D>::value);
static_assert(!std::is_aggregate<E>::value);
static_assert(std::is_aggregate<F>::value);
static_assert(std::is_aggregate<U>::value);
static_assert(!std::is_aggregate<G>::value);
static_assert(std::is_aggregate<H>::value);
static_assert(!std::is_aggregate<int>::value);
static_assert(std::is_aggregate<int[2]>::value);
int main(){ std::printf("ok\n"); return 0; }
