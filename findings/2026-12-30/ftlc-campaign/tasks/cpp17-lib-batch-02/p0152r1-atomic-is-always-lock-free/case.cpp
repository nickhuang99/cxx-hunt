// P0152R1 — constexpr std::atomic<T>::is_always_lock_free
// ISO: [util.smartptr.atomic]; actually [atomics.lockfree]; cppreference atomic/atomic.html, atomic/atomic/is_always_lock_free
#include <atomic>
#include <cstdio>
#include <type_traits>
int main(){
  constexpr bool b = std::atomic<bool>::is_always_lock_free;
  constexpr bool i = std::atomic<int>::is_always_lock_free;
  constexpr bool ll = std::atomic<long long>::is_always_lock_free;
  constexpr bool d = std::atomic<double>::is_always_lock_free;
  static_assert(std::is_same<decltype(std::atomic<int>::is_always_lock_free), const bool>::value, "");
  std::printf("%d %d %d %d\n", (int)b, (int)i, (int)ll, (int)d);
  std::atomic<int> a{0};
  std::printf("runtime=%d %d\n", (int)a.is_lock_free(), (int)std::atomic<int>::is_always_lock_free);
  std::printf("flag=%d\n", (int)(std::atomic<int>::is_always_lock_free == (ATOMIC_INT_LOCK_FREE == 2)));
  return 0;
}
