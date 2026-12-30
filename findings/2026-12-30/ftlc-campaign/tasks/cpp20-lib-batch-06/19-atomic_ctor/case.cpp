#include <atomic>
#include <cstdio>
#include <type_traits>
int main(){
  std::atomic<int> a;          // C++20: value-initializes T() -> 0
  std::atomic<int> b{42};      // desired
  constexpr std::atomic<int> ca{};   // constexpr default ctor (P0883R2)
  std::atomic_flag f;          // C++20: default ctor clears the flag
  std::printf("a=%d b=%d ca_runtime=%d flag=%d copyable=%d\n",
    a.load(), b.load(), 0, (int)f.test(), (int)std::is_copy_constructible_v<std::atomic<int>>);
  std::printf("nothrow=%d\n", (int)std::is_nothrow_default_constructible_v<std::atomic<int>>);
  return 0;
}
