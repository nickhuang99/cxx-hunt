#include <memory>
#include <iostream>
#include <utility>
struct Foo { int v; };
int main(){
  auto s1 = std::make_shared<Foo>(Foo{1});
  auto s2 = std::make_shared<Foo>(Foo{2});
  std::weak_ptr<Foo> w1 = s1, w2 = s2;
  swap(w1, w2);                       // ADL -> std::swap(weak_ptr&, weak_ptr&) specialization
  std::cout << "adl=" << w1.lock()->v << "," << w2.lock()->v << "|";
  std::swap(w1, w2);
  std::cout << "std=" << w1.lock()->v << "," << w2.lock()->v << "|";
  // boundary: swap with an empty weak_ptr
  std::weak_ptr<Foo> e;
  swap(e, w1);
  std::cout << "empty=" << (e.expired()) << "," << (w1.expired()) << "|";
  swap(e, w1);
  std::cout << "back=" << w1.lock()->v << "," << e.expired() << "|";
  // boundary: swap must preserve control-block sharing and use_count
  std::weak_ptr<Foo> w3 = w1;
  swap(w1, w3);
  std::cout << "cnt=" << s1.use_count() << "," << s2.use_count() << "|";
  std::cout << "noex=" << noexcept(swap(w1, w3)) << "|";
  std::cout << "\n";
}
