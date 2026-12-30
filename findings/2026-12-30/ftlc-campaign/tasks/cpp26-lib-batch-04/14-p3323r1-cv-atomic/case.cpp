// P3323R1 DR11/20: cv-qualified types in std::atomic and std::atomic_ref (C++26)
// P3323: atomic<const T> is ill-formed; atomic_ref<const T> is valid with value_type = remove_cv_t<T>
#include <atomic>
#include <type_traits>
#include <cstdio>
const int g = 5;
int main() {
  const int c = 7;
  std::atomic_ref<const int> r(const_cast<int&>(c));
  static_assert(std::is_same_v<std::atomic_ref<const int>::value_type, int>);
  static_assert(std::is_same_v<std::atomic_ref<volatile int>::value_type, int>);
  std::printf("%d %d\n", r.load(), (int)r.is_lock_free());
}
