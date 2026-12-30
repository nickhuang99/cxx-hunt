#include <memory>
#include <iostream>
#include <utility>
struct Foo { int v; };
int main(){
  auto p1 = std::make_shared<Foo>(Foo{100});
  auto p2 = std::make_shared<Foo>(Foo{200});
  swap(p1, p2);
  std::cout << "adl=" << p1->v << "," << p2->v << "|";
  std::swap(p1, p2);
  std::cout << "std=" << p1->v << "," << p2->v << "|";
  // boundary: swap with an empty shared_ptr
  std::shared_ptr<Foo> e;
  swap(e, p1);
  std::cout << "empty=" << (e != nullptr) << "," << (p1 == nullptr) << "|";
  swap(e, p1);
  std::cout << "back=" << p1->v << "," << (e == nullptr) << "|";
  // boundary: swap moves the whole control block (use_count is preserved on the same pointee)
  std::shared_ptr<Foo> alias = p2;
  std::cout << "cnt=" << p2.use_count() << "," << alias.use_count() << "|";
  swap(p2, alias);
  std::cout << "same=" << (p2.get() == alias.get()) << "|";
  std::cout << "noex=" << noexcept(swap(p1, p2)) << "|";
  std::cout << "\n";
}
