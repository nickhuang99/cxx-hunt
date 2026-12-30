// deduction guides for std::shared_ptr (C++17, P0433R2)
//   template<class T> shared_ptr(std::weak_ptr<T>) -> shared_ptr<T>
//   template<class T, class D> shared_ptr(std::unique_ptr<T,D>) -> shared_ptr<T>
#include <memory>
#include <cstdio>
#include <type_traits>
int main() {
  auto sp = std::make_shared<int>(42);
  std::weak_ptr w{sp};           // weak_ptr guide
  std::shared_ptr p2{w};         // explicit guide (1) used
  static_assert(std::is_same<decltype(p2), std::shared_ptr<int>>::value, "shared_ptr from weak_ptr");
  std::shared_ptr p3{std::make_unique<int>(7)};
  static_assert(std::is_same<decltype(p3), std::shared_ptr<int>>::value, "shared_ptr from unique_ptr");
  std::unique_ptr<int[]> up(new int[3]{1,2,3});
  std::shared_ptr p4{std::move(up)};
  static_assert(std::is_same<decltype(p4), std::shared_ptr<int[]>>::value, "shared_ptr<int[]> from unique_ptr<int[]>");
  std::weak_ptr<int> w2 = p2;
  std::weak_ptr w3{p2};          // weak_ptr guide from mutably-typed shared_ptr
  static_assert(std::is_same<decltype(w3), std::weak_ptr<int>>::value, "weak_ptr guide");
  printf("p2=%d p3=%d p4=%d w2_ok=%d\n", *p2, *p3, p4[2], (w2.lock() == p2) ? 1 : 0);
  return 0;
}
