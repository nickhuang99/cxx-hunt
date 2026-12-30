// P0859R0 (DR11) Specify when constexpr function definitions are needed for constant evaluation
// ISO C++20 [dcl.constexpr], [expr.const.defns] "needed for constant evaluation"; FTM __cpp_constexpr_in_decltype
#include <cstdio>
constexpr int f(int x) { return x * 2; }
template <class T> constexpr int tf(T t) { return (int)sizeof(T) + t; }
int arr[f(3)];                              // constant evaluation in a declaration: needs f's definition
struct S { static constexpr int v = tf(1); };
constexpr int k = f(21);
int main() {
    std::printf("arr=%zu v=%d k=%d\n", sizeof(arr), S::v, k);
    return 0;
}
