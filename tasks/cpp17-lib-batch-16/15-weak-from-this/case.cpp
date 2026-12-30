// std::enable_shared_from_this<T>::weak_from_this (C++17, P0033R1)
// why: lets a shared_ptr-managed object hand out a non-owning weak_ptr without throwing when unowned.
#include <memory>
#include <cstdio>
#include <type_traits>
struct S : std::enable_shared_from_this<S> {
  std::weak_ptr<S> self() { return weak_from_this(); }
  std::weak_ptr<const S> cself() const { return weak_from_this(); }
};
int main() {
  auto sp = std::make_shared<S>();
  long u0 = sp.use_count();
  auto w = sp->self();
  long u1 = sp.use_count();
  auto cw = sp->cself();
  long u2 = sp.use_count();
  static_assert(std::is_same<decltype(w), std::weak_ptr<S>>::value, "non-const -> weak_ptr<S>");
  static_assert(std::is_same<decltype(cw), std::weak_ptr<const S>>::value, "const -> weak_ptr<const S>");
  static_assert(noexcept(std::declval<S&>().weak_from_this()), "noexcept");
  auto locked = w.lock();
  int eq = (locked == sp) ? 1 : 0;
  int ceq = (cw.lock().get() == sp.get()) ? 1 : 0;
  long u3 = sp.use_count();
  S plain;
  auto w2 = plain.weak_from_this();
  printf("lock_eq=%d c_lock_eq=%d u0=%ld u1=%ld u2=%ld u3=%ld unowned_expired=%d\n",
         eq, ceq, u0, u1, u2, u3, w2.expired() ? 1 : 0);
  return 0;
}
