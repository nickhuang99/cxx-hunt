#include <memory>
#include <cstdio>
template<class A> concept has_iae = requires { typename A::is_always_equal; };
int main(){
  // P2868R3: std::allocator<T>::is_always_equal was removed in C++26
  printf("has_iae=%d\n", (int)has_iae<std::allocator<int>>);
  printf("traits_iae=%d\n", (int)std::allocator_traits<std::allocator<int>>::is_always_equal::value);
}
