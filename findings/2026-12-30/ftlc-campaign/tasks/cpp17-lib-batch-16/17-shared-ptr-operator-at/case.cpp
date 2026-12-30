// std::shared_ptr<T>::operator[] (C++17, P0414R2) — array element access for shared_ptr<T[]>
// why: shared_ptr<T[]> gained the array subscript and T[N] support so arrays can be shared like pointers.
#include <memory>
#include <cstdio>
#include <type_traits>
#include <cstddef>
int main() {
  std::shared_ptr<int[]> p(new int[10]{0,1,2,3,4,5,6,7,8,9});
  long sum = 0;
  for (std::size_t i = 0; i < 10; ++i) sum += p[i];
  const std::shared_ptr<int[]> cp(new int[3]{7,8,9});
  cp[1] = 80; // element_type& operator[](...) const : writable through const shared_ptr
  static_assert(std::is_same<decltype(p[0]), int&>::value, "returns element_type&");
  printf("sum=%ld cp=%d,%d,%d size_ok=%d\n", sum, cp[0], cp[1], cp[2], (int)(sizeof(int[10]) > 0));
  // shared_ptr<T[N]> (C++17)
  std::shared_ptr<int[3]> fixed(new int[3]{4,5,6});
  printf("fixed=%d,%d,%d\n", fixed[0], fixed[1], fixed[2]);
  return 0;
}
