#include <memory>
#include <cstdio>
#include <type_traits>
struct B { virtual ~B(){} virtual int id() const { return 1; } };
struct D : B { int id() const override { return 2; } int extra = 5; };
struct Other { int z = 9; };
int main(){
  // static / dynamic / const / reinterpret pointer_cast on the const& overload (C++11/17 forms)
  auto d = std::make_shared<D>();
  auto b = std::static_pointer_cast<B>(d);
  auto d2 = std::dynamic_pointer_cast<D>(b);
  printf("static=%d dynamic=%d\n", b->id(), d2 ? d2->id() : 0);
  auto pure = std::make_shared<B>();
  auto fail = std::dynamic_pointer_cast<D>(pure);
  printf("dyn_fail_empty=%d\n", (int)(fail == nullptr));
  std::shared_ptr<const D> cd = d;                 // const<D> -> D via const_pointer_cast
  auto nc = std::const_pointer_cast<D>(cd);
  printf("const=%d\n", nc->id());
  std::shared_ptr<void> vp(d, d.get());
  auto rc = std::reinterpret_pointer_cast<D>(vp);
  printf("reinterpret=%d %d\n", rc ? rc->id() : 0, rc->extra);
  // ownership sharing: all casts share the control block
  printf("use_count=%ld\n", (long)b.use_count());
  printf("owner=%d %d\n", (int)(!b.owner_before(d) && !d.owner_before(b)), (int)(!nc.owner_before(d)));
  // null source stays empty
  std::shared_ptr<D> nul;
  printf("null=%d %d\n", (int)(std::static_pointer_cast<B>(nul) == nullptr), (int)(std::dynamic_pointer_cast<D>(nul) == nullptr));
  // noexcept contracts
  static_assert(noexcept(std::static_pointer_cast<B>(d)), "");
  static_assert(noexcept(std::dynamic_pointer_cast<D>(b)), "");
  static_assert(noexcept(std::const_pointer_cast<D>(cd)), "");
  static_assert(noexcept(std::reinterpret_pointer_cast<D>(vp)), "");
  static_assert(std::is_same<decltype(std::static_pointer_cast<B>(d)), std::shared_ptr<B>>::value, "type");
  static_assert(std::is_same<decltype(std::reinterpret_pointer_cast<Other>(vp)), std::shared_ptr<Other>>::value, "type2");
  return 0;
}
