// probe: ftlc models std::vector<int>::iterator (and string::iterator) as a raw pointer.
// gcc/clang: __normal_iterator (class with base()), so sentinel_for<Snt, vec::iterator> is FALSE
// for a sentinel that only compares against int*.
#include <iterator>
#include <vector>
#include <string>
#include <type_traits>
#include <cstdio>
struct Snt {
  int* end = nullptr;
  friend bool operator==(int* p, Snt s){ return p == s.end; }
  friend bool operator==(Snt s, int* p){ return p == s.end; }
};
int main(){
  using VI = std::vector<int>::iterator;
  std::printf("vi_is_intptr=%d si_is_charptr=%d traits_same_as_ptr=%d snt_vi=%d ptr_vi=%d snt_pi=%d\n",
    (int)std::is_same_v<VI, int*>,
    (int)std::is_same_v<std::string::iterator, char*>,
    (int)std::is_same_v<std::iterator_traits<VI>, std::iterator_traits<int*>>,
    (int)std::sentinel_for<Snt, VI>,
    (int)std::sentinel_for<int*, VI>,
    (int)std::sentinel_for<Snt, int*>);
  return 0;
}
