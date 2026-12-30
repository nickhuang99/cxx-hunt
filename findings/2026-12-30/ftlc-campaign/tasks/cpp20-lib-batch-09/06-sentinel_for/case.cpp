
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

// sentinel_for<S,I>: semiregular S + weakly-equality-comparable with I
struct Snt {
  int* end = nullptr;
  friend bool operator==(int* p, Snt s){ return p == s.end; }
  friend bool operator==(Snt s, int* p){ return p == s.end; }
};
struct BadSnt {  // non-comparable
  friend bool operator==(const BadSnt&, const BadSnt&) = default;
};
int main(){
  std::printf("ptr_ptr=%d ptr_long=%d ptr_snt=%d ptr_badsnt=%d viter_snt=%d\n",
    (int)std::sentinel_for<int*, int*>, (int)std::sentinel_for<long, int*>,
    (int)std::sentinel_for<Snt, int*>, (int)std::sentinel_for<BadSnt, int*>,
    (int)std::sentinel_for<Snt, std::vector<int>::iterator>);
  static_assert(std::sentinel_for<int*, int*>);
  static_assert(!std::sentinel_for<long, int*>);
  return 0;
}
