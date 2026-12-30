#include <memory>
#include <iostream>
struct Del { int tag; void operator()(int* p) const { delete p; } };
static void fn_del(int* p) { delete p; }
int main(){
  Del d{42};
  std::shared_ptr<int> p(new int(5), d);
  Del* got = std::get_deleter<Del>(p);
  std::cout << "got=" << (got != nullptr) << "," << (got ? got->tag : -1) << "|";
  // boundary: a different deleter type returns nullptr
  std::cout << "wrong=" << (std::get_deleter<std::default_delete<int>>(p) != nullptr) << "|";
  // boundary: function-pointer deleter
  std::shared_ptr<int> r(new int(4), fn_del);
  void (*f)(int*) = fn_del;
  std::cout << "fn=" << (std::get_deleter<void(*)(int*)>(r) != nullptr) << "," << (*std::get_deleter<void(*)(int*)>(r) == f) << "|";
  // boundary: make_shared owns no user deleter
  auto m = std::make_shared<int>(9);
  std::cout << "mk=" << (std::get_deleter<Del>(m) == nullptr) << "|";
  // boundary: const T& parameter accepts shared_ptr<T>, const-correctness of noexcept
  const std::shared_ptr<int>& cp = p;
  std::cout << "const=" << (std::get_deleter<Del>(cp) != nullptr) << "|";
  std::cout << "noex=" << noexcept(std::get_deleter<Del>(cp)) << "|";
  // boundary: deleter used by a shared_ptr<Base> built from shared_ptr<Derived> is NOT carried over (aliasing)
  std::cout << "alias=" << (std::get_deleter<Del>(std::shared_ptr<int>(p, p.get())) != nullptr) << "|";
  {
    Del copy{7};
    std::shared_ptr<int> q(new int(1), copy);
    std::cout << "copy=" << (std::get_deleter<Del>(q)->tag) << "|";
  }
  std::cout << "\n";
}
