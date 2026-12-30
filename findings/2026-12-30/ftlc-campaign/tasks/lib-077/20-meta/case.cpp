// meta — metaprogramming library (C++11 <type_traits>): integral_constant / conditional / is_same / enable_if
#include <type_traits>
#include <cstdio>
template<class T> typename std::enable_if<std::is_integral<T>::value,int>::type id(T v){ return (int)v; }
template<class T> typename std::enable_if<std::is_floating_point<T>::value,int>::type id(T v){ return (int)v*10; }
struct A {}; struct B : A {};
int main(){
  std::printf("same=%d cond=%d\n", (int)std::is_same<int,std::conditional<true,int,long>::type>::value, (int)std::is_same<std::integral_constant<int,3>::value_type,int>::value);
  std::printf("id=%d %d\n", id(4), id(2.5));
  std::printf("base=%d const=%d arith=%d\n", (int)std::is_base_of<A,B>::value, (int)std::is_const<const int>::value, (int)std::is_arithmetic<char>::value);
  std::printf("rank=%zu size=%zu\n", (size_t)std::rank<int[3][4]>::value, (size_t)std::extent<int[3][4],1>::value);
  return 0;
}
