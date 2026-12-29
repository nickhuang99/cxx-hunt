// N3928: static_assert with no message (C++17)
// [dcl.spec.auto]... cppreference: language/static_assert.html  "static_assert(bool-constexpr); (2) (since C++17)"
#include <cstdio>
#include <type_traits>
static_assert(sizeof(int) >= 4);
static_assert(std::is_integral<int>::value);
template<class T> struct S { static_assert(sizeof(T) > 0); static constexpr int n = sizeof(T); };
static_assert(S<char>::n == 1);
int main(){ static_assert(1 + 1 == 2); std::printf("ok %d\n", S<short>::n); return 0; }
