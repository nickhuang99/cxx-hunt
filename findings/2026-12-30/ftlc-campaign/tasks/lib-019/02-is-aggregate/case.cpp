#include <type_traits>
#include <cstdio>
struct A { int x; double y; };
struct B { int x; B(int) : x(0) {} int y; };          // user-provided ctor -> not aggregate
class C { int x; };                                     // private member -> not aggregate
struct D { int x = 1; int y = 2; };                     // NSDMI ok (C++14)
struct E { A a; int arr[2]; };
struct F { F() = default; int x; };                     // user-provided? no, defaulted -> aggregate
int main() {
  printf("%d %d %d %d %d %d\n",
    (int)std::is_aggregate_v<A>, (int)std::is_aggregate_v<B>, (int)std::is_aggregate_v<C>,
    (int)std::is_aggregate_v<D>, (int)std::is_aggregate_v<E>, (int)std::is_aggregate_v<F>);
}
