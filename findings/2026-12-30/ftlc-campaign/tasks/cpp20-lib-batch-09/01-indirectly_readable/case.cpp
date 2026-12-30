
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

// indirectly_readable: int*, vector iterator, const_iterator; negative: non-dereferenceable
struct NotDeref { using value_type = int; };
struct ReadProxy {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int operator*() const;
};
template<class I> constexpr bool IR = std::indirectly_readable<I>;
int main(){
  std::printf("ptr=%d viter=%d cviter=%d lister=%d str=%d notderef=%d proxy=%d\n",
    (int)IR<int*>, (int)IR<std::vector<int>::iterator>, (int)IR<std::vector<int>::const_iterator>,
    (int)IR<std::list<int>::iterator>, (int)IR<std::string::const_iterator>,
    (int)IR<NotDeref>, (int)IR<ReadProxy>);
  static_assert(std::indirectly_readable<int*>);
  static_assert(!std::indirectly_readable<NotDeref>);
  return 0;
}
