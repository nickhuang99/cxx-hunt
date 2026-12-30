// P2502R2 [coroutine.generator] promise_type::operator new overload (1):
//   void* operator new(size_t size) requires same_as<Allocator,void> || default_initializable<Allocator>;
// std::generator<int> has Allocator = void  =>  the overload must be present.
// ftlc coroutine.hpp:441 writes  requires(!is_void_v<Al> && is_default_constructible_v<Al>)
// which EXCLUDES the default Allocator=void case -> gcc/clang accept, ftlc rejects.
#include <generator>
#include <cstddef>
#include <cstdio>
int main(){
  using P = std::generator<int>::promise_type;
  void* p = P::operator new(static_cast<std::size_t>(64));
  std::printf("%d\n", (int)(p != nullptr));
  P::operator delete(p, static_cast<std::size_t>(64));
}
