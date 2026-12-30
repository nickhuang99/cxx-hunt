// cpp23-lib-batch-17 / reference_wrapper deduction guide (LWG 2993; P2655R3-era utility/functional/reference wrapper/deduction guides)
#include <functional>
#include <type_traits>
#include <cstdio>
int main() {
  int x = 5;
  const int cx = 6;
  std::reference_wrapper rw(x);            // CTAD -> reference_wrapper<int>
  std::reference_wrapper rwc(cx);          // -> reference_wrapper<const int>
  std::reference_wrapper rw2 = rw;         // copy: wrapper, not T&
  auto r = std::ref(x);
  static_assert(std::is_same_v<decltype(rw), std::reference_wrapper<int>>);
  static_assert(std::is_same_v<decltype(rwc), std::reference_wrapper<const int>>);
  static_assert(std::is_same_v<decltype(rw2), std::reference_wrapper<int>>);
  static_assert(std::is_trivially_copyable_v<std::reference_wrapper<int>>);
  rw.get() = 7;
  std::printf("x=%d cx=%d same=%d\n", x, rwc.get(), (int)(&rw2.get() == &x));
  // negative: no guide for rvalue -> deduction fails; check with a trait using a helper
  struct NoCopy { NoCopy() = default; NoCopy(const NoCopy&) = delete; };
  NoCopy nc;
  std::reference_wrapper rwnc(nc);
  static_assert(std::is_same_v<decltype(rwnc), std::reference_wrapper<NoCopy>>);
  std::printf("nc_ok=%d\n", (int)(&rwnc.get() == &nc));
}
