// std::dynamic_extent (C++20, [span.overview] / P0122R7)
// why: the sentinel extent value meaning "runtime size"; equals size_t(-1) and is
//      the default extent template argument of std::span.
#include <span>
#include <cstdint>
#include <cstdio>
#include <array>
#include <limits>
#include <type_traits>

int main() {
  static_assert(std::dynamic_extent == std::numeric_limits<std::size_t>::max());
  std::printf("dynamic_extent_is_max=%d\n", (int)(std::dynamic_extent == (std::size_t)-1));
  // span<T> defaults to dynamic extent; span<T,N> has static extent N
  static_assert(std::span<int>::extent == std::dynamic_extent);
  static_assert(std::span<int, 4>::extent == 4);
  std::printf("default_dyn=%d static4=%d\n",
              (int)(std::span<int>::extent == std::dynamic_extent),
              (int)(std::span<int, 4>::extent == 4));

  int arr[6] = {0, 1, 2, 3, 4, 5};
  std::span<int> d(arr);                 // dynamic extent, size 6
  std::span<int, 6> st(arr);             // static extent 6
  std::printf("dyn_size=%zu static_size=%zu static_size_bytes=%zu\n",
              (size_t)d.size(), (size_t)st.size(), (size_t)st.size_bytes());
  // dynamic extent with runtime size != declared when constructing from array
  std::span<int> part(arr, 3);
  std::printf("part_size=%zu\n", (size_t)part.size());
  // subspan returns default (dynamic) extent unless a compile-time count is given
  auto sub1 = d.subspan(2);
  auto sub2 = d.subspan<2, 3>();
  std::printf("sub1_ext_dyn=%d sub1_size=%zu sub2_ext=%zu sub2_size=%zu\n",
              (int)(decltype(sub1)::extent == std::dynamic_extent),
              (size_t)sub1.size(), (size_t)decltype(sub2)::extent, (size_t)sub2.size());
  // first/last with compile-time counts give static extents
  auto f2 = d.first<2>();
  auto l2 = d.last<2>();
  std::printf("first2=%zu last2=%zu\n", (size_t)decltype(f2)::extent, (size_t)decltype(l2)::extent);
  // as_bytes of a static-extent span has static extent sizeof(T)*N
  auto b = std::as_bytes(st);
  std::printf("as_bytes_ext=%zu\n", (size_t)decltype(b)::extent);
  // empty dynamic span
  std::span<int> e;
  std::printf("empty_size=%zu data_null=%d\n", (size_t)e.size(), (int)(e.data() == nullptr));
  return 0;
}
