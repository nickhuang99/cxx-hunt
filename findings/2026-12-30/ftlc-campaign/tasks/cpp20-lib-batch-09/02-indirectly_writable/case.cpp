
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <iterator>

// indirectly_writable<Out,T>: int* writable with int, not with const char*; back_insert_iterator writable with int
struct OutProxy {
  void operator=(int) {}
};
struct WI {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  WI& operator++() { ++p; return *this; }
  WI operator++(int) { auto t = *this; ++p; return t; }
};
int main(){
  std::printf("ptr_int=%d ptr_cchar=%d ptr_void=%d backins=%d ostream_it=%d\n",
    (int)std::indirectly_writable<int*, int>,
    (int)std::indirectly_writable<int*, const char*>,
    (int)std::indirectly_writable<int*, void>,
    (int)std::indirectly_writable<std::back_insert_iterator<std::vector<int>>, int>,
    (int)std::indirectly_writable<std::ostream_iterator<int>, int>);
  static_assert(std::indirectly_writable<int*, int>);
  static_assert(!std::indirectly_writable<int*, const char*>);
  return 0;
}
