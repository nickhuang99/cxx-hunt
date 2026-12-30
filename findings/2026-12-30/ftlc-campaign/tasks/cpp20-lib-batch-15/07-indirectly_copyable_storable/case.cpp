#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// indirectly_copyable_storable: copy via an intermediate object; requires copyable value type.
struct NoCopy {
  NoCopy() = default; NoCopy(const NoCopy&) = delete;
  NoCopy& operator=(const NoCopy&) = delete;
  NoCopy(NoCopy&&) = default; NoCopy& operator=(NoCopy&&) = default;
};
struct NoCopyIt {
  using value_type = NoCopy; using difference_type = std::ptrdiff_t;
  NoCopy& operator*() const;
  NoCopyIt& operator++();
  NoCopyIt operator++(int);
};
template<class A,class B> constexpr bool ics = std::indirectly_copyable_storable<A,B>;
int main(){
  std::printf("pi=%d pc=%d nocopy=%d\n",
    (int)ics<int*, int*>, (int)ics<int*, const int*>, (int)ics<NoCopyIt, int*>);
  static_assert(std::indirectly_copyable_storable<int*, int*>);
  static_assert(!std::indirectly_copyable_storable<int*, const int*>);
  return 0;
}
