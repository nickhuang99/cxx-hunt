#include <generator>
#include <memory>
#include <cstdio>
static int allocs = 0, deallocs = 0;
template <class T> struct CA : std::allocator<T> {
  using std::allocator<T>::allocator;
  T* allocate(std::size_t n){ allocs++; return std::allocator<T>::allocate(n); }
  void deallocate(T* p, std::size_t n) noexcept { deallocs++; std::allocator<T>::deallocate(p, n); }
};
static std::generator<int, void, CA<std::byte>> gen(){ co_yield 7; }
int main(){
  int s = 0;
  for (int v : gen()) s += v;
  printf("%d %d %d\n", s, allocs, deallocs);
}
