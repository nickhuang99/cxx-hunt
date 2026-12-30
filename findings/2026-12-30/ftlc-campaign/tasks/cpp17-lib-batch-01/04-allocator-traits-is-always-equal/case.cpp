// N4258 — allocator_traits::is_always_equal + noexcept cleanups (allocator propagation traits are traits,
// not members of the allocator; std::allocator is always-equal; vector swap is noexcept).
#include <cstdio>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

// Stateful allocator that declares is_always_equal = false
template <class T>
struct StateAlloc {
  using value_type = T;
  using is_always_equal = std::false_type;
  int id;
  explicit StateAlloc(int i = 0) : id(i) {}
  template <class U> StateAlloc(const StateAlloc<U>& o) : id(o.id) {}
  T* allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>{}.deallocate(p, n); }
  template <class U> bool operator==(const StateAlloc<U>& o) const { return id == o.id; }
  template <class U> bool operator!=(const StateAlloc<U>& o) const { return id != o.id; }
};

// Empty allocator without is_always_equal -> traits must default to is_empty (true)
template <class T>
struct EmptyAlloc {
  using value_type = T;
  T* allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>{}.deallocate(p, n); }
  template <class U> bool operator==(const EmptyAlloc<U>&) const { return true; }
  template <class U> bool operator!=(const EmptyAlloc<U>&) const { return false; }
};

int main() {
  using AT = std::allocator_traits<std::allocator<int>>;
  static_assert(AT::is_always_equal::value, "std::allocator is always equal");
  static_assert(std::is_same<AT::is_always_equal, std::true_type>::value, "");
  static_assert(!std::allocator_traits<StateAlloc<int>>::is_always_equal::value, "declared false");
  static_assert(std::allocator_traits<EmptyAlloc<int>>::is_always_equal::value, "empty default true");
  static_assert(std::allocator<int>::is_always_equal::value, "allocator owns is_always_equal too");
  static_assert(std::is_same<AT::propagate_on_container_copy_assignment, std::false_type>::value, "");
  static_assert(std::is_same<AT::propagate_on_container_move_assignment, std::true_type>::value, "");
  static_assert(std::is_same<AT::propagate_on_container_swap, std::false_type>::value, "");
  static_assert(std::is_nothrow_move_constructible<std::vector<int>>::value, "vector move ctor noexcept");
  static_assert(std::is_nothrow_move_assignable<std::vector<int>>::value, "vector move assign noexcept");
  bool sw_noexcept = noexcept(std::declval<std::vector<int>&>().swap(std::declval<std::vector<int>&>()));
  bool ctor_eq_noexcept = noexcept(std::declval<std::allocator<int>&>().allocate(1));
  std::vector<int> v1{1, 2}, v2{3};
  v1.swap(v2);
  std::printf("is_always_equal=%d/%d/%d alloc_eq=%d move_noexcept=%d swap_noexcept=%d alloc_noexcept=%d swap_size=%zu/%zu md:%zu\n",
              (int)AT::is_always_equal::value,
              (int)std::allocator_traits<StateAlloc<int>>::is_always_equal::value,
              (int)std::allocator_traits<EmptyAlloc<int>>::is_always_equal::value,
              (int)std::allocator<int>::is_always_equal::value,
              (int)std::is_nothrow_move_constructible<std::vector<int>>::value,
              (int)sw_noexcept, (int)ctor_eq_noexcept,
              v1.size(), v2.size(), std::size_t(AT::max_size(v1.get_allocator()) == std::allocator_traits<std::allocator<int>>::max_size(v1.get_allocator()) ? 1 : 0));
  return 0;
}
