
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

// weakly_incrementable: int* yes; InIter yes; no-increment type no; unsigned difference_type no
struct Inc {
  using difference_type = std::ptrdiff_t;
  Inc& operator++(); Inc operator++(int);
  bool operator==(const Inc&) const = default;
};
struct BadDiff {
  using difference_type = unsigned;
  BadDiff& operator++(); BadDiff operator++(int);
};
struct NoInc { using difference_type = std::ptrdiff_t; };
int main(){
  std::printf("ptr=%d inc=%d baddiff=%d noinc=%d bool=%d\n",
    (int)std::weakly_incrementable<int*>, (int)std::weakly_incrementable<Inc>,
    (int)std::weakly_incrementable<BadDiff>, (int)std::weakly_incrementable<NoInc>,
    (int)std::weakly_incrementable<bool>);
  static_assert(std::weakly_incrementable<int*>);
  static_assert(!std::weakly_incrementable<NoInc>);
  return 0;
}
