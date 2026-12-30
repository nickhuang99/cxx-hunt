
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

// incrementable = regular + weakly_incrementable; needs equality_comparable
struct NoEq {
  using difference_type = std::ptrdiff_t;
  NoEq& operator++(); NoEq operator++(int);
};
struct WithEq {
  using difference_type = std::ptrdiff_t;
  WithEq& operator++(); WithEq operator++(int);
  bool operator==(const WithEq&) const = default;
};
int main(){
  std::printf("ptr=%d witheq=%d noeq=%d viter=%d\n",
    (int)std::incrementable<int*>, (int)std::incrementable<WithEq>,
    (int)std::incrementable<NoEq>, (int)std::incrementable<std::vector<int>::iterator>);
  static_assert(std::incrementable<int*>);
  static_assert(!std::incrementable<NoEq>);
  return 0;
}
