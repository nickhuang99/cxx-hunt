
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

// sized_sentinel_for = sentinel_for + operator- returns a type satisfying sized_sentinel_for's difference_type (+ swappable)
struct SntNoSub {
  int* end = nullptr;
  friend bool operator==(int* p, SntNoSub s){ return p == s.end; }
  friend bool operator==(SntNoSub s, int* p){ return p == s.end; }
};
struct SntSub {
  int* end = nullptr;
  friend bool operator==(int* p, SntSub s){ return p == s.end; }
  friend bool operator==(SntSub s, int* p){ return p == s.end; }
  friend std::ptrdiff_t operator-(int* p, SntSub s){ return p - s.end; }
  friend std::ptrdiff_t operator-(SntSub s, int* p){ return s.end - p; }
};
int main(){
  int a[4] = {1,2,3,4};
  std::printf("ptr_ptr=%d ptr_sntnosub=%d ptr_sntsub=%d long_ptr=%d dist=%td\n",
    (int)std::sized_sentinel_for<int*, int*>, (int)std::sized_sentinel_for<SntNoSub, int*>,
    (int)std::sized_sentinel_for<SntSub, int*>, (int)std::sized_sentinel_for<long, int*>,
    (int*)0 ? 0 : (std::ptrdiff_t)((a+4) - SntSub{a+4}));
  static_assert(std::sized_sentinel_for<int*, int*>);
  static_assert(!std::sized_sentinel_for<SntNoSub, int*>);
  return 0;
}
