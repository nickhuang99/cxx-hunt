// [saferecl.hp.holder] / P2530R3 (C++26, <hazard_pointer>):
//   class hazard_pointer { bool empty() const noexcept;
//     template<class T> T* protect(const atomic<T*>& src) noexcept;
//     template<class T> bool try_protect(T*& ptr, const atomic<T*>& src) noexcept;
//     template<class T> void reset_protection(const T* ptr) noexcept; void reset_protection(nullptr_t = nullptr) noexcept; };
#include <hazard_pointer>
#include <atomic>
#include <cstdio>
int main() {
  std::atomic<int*> src{new int(5)};
  std::hazard_pointer hp = std::make_hazard_pointer();
  std::printf("empty=%d\n", (int)hp.empty());
  int* p = hp.protect(src);
  std::printf("p=%d\n", *p);
  hp.reset_protection();
  std::printf("empty2=%d\n", (int)hp.empty());
}
