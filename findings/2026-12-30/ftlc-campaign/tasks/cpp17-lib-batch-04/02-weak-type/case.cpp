// P0163R0 shared_ptr<T>::weak_type
#include <memory>
#include <type_traits>
#include <cstdio>
template<class T> using wt = typename std::shared_ptr<T>::weak_type;
static_assert(std::is_same<wt<int>, std::weak_ptr<int>>::value, "weak_type<int>");
static_assert(std::is_same<wt<const int>, std::weak_ptr<const int>>::value, "weak_type<const int>");
static_assert(std::is_same<wt<void>, std::weak_ptr<void>>::value, "weak_type<void>");
static_assert(std::is_same<wt<int[]>, std::weak_ptr<int[]>>::value, "weak_type<int[]>");
struct S { int x; };
static_assert(std::is_same<wt<S>, std::weak_ptr<S>>::value, "weak_type<S>");
int main(){
  std::shared_ptr<S> sp = std::make_shared<S>(S{5});
  std::shared_ptr<S>::weak_type w = sp;
  auto sp2 = w.lock();
  std::printf("use=%ld %d\n", sp2.use_count(), sp2->x);
  w.reset(); sp.reset();
  std::printf("expired=%d\n", (int)w.expired());
  return 0;
}
