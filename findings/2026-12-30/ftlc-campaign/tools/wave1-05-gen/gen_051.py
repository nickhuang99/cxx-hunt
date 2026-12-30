from common import emit

B = "lib-051"
C = []
C.append(r'''#include <iostream>
struct A { virtual ~A() {} virtual void f() { std::cout << "A\n"; } };
struct B : A { void f() final { std::cout << "B\n"; } };
int main() { B b; A* p = &b; p->f(); return 0; }
''')
C.append(r'''#include <iostream>
struct A { virtual ~A() {} virtual int f() { return 1; } };
struct B : A { int f() override { return 2; } };
int main() { B b; A* p = &b; std::cout << p->f() << "\n"; return 0; }
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v(5, -1);
  std::iota(v.begin(), v.end(), 10);
  bool ok = (v[0] == 10 && v[4] == 14);
  std::cout << (ok ? "ok " : "bad ") << v[0] << "," << v[4] << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  int a[5] = {1,2,3,4,5};
  int b[5] = {0};
  int* end = std::uninitialized_copy_n(a, 3, b);
  std::cout << (end - b) << " " << b[0] << b[1] << b[2] << b[3] << "\n";
  std::destroy(b, b + 3);
  return (end == b + 3 && b[2] == 3 && b[3] == 0) ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <vector>
#include <iostream>
int main() {
  using T = std::allocator_traits<std::allocator<int>>;
  static_assert(T::is_always_equal::value == true, "always equal");
  std::vector<int> v;
  T::allocator_type a;
  int* p = T::allocate(a, 4);
  T::construct(a, p, 42);
  int x = *p;
  T::destroy(a, p);
  T::deallocate(a, p, 4);
  std::cout << x << "\n";
  return x == 42 ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <scoped_allocator>
#include <vector>
#include <string>
#include <iostream>
int main() {
  using T = std::allocator_arg_t;
  std::vector<int> v(std::allocator_arg, std::allocator<int>());
  v.push_back(7);
  static_assert(std::is_same<T, std::allocator_arg_t>::value, "tag");
  std::cout << v[0] << "\n";
  return v[0] == 7 ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  int x = 1;
  std::declare_reachable(&x);
  std::undeclare_reachable(&x);
  std::cout << "gc-ok\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  int x = 2;
  void* p = std::declare_reachable(&x);
  std::undeclare_reachable(p);
  std::cout << (std::get_pointer_safety() == std::pointer_safety::strict ? "strict" :
                std::get_pointer_safety() == std::pointer_safety::preferred ? "preferred" : "relaxed") << "\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  int a[3] = {1,2,3};
  std::declare_no_pointers(reinterpret_cast<char*>(a), sizeof(a));
  std::cout << a[0] << "\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  char buf[8] = {0};
  std::declare_no_pointers(buf, sizeof(buf));
  std::undeclare_no_pointers(buf, sizeof(buf));
  std::cout << sizeof(buf) << "\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  static_assert(std::pointer_safety::relaxed != std::pointer_safety::preferred, "enum");
  static_assert(std::pointer_safety::preferred != std::pointer_safety::strict, "enum2");
  std::cout << "enum-ok\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  std::pointer_safety ps = std::get_pointer_safety();
  std::cout << (ps == std::pointer_safety::relaxed) << "\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(10);
  auto q = p;
  std::weak_ptr<int> w = p;
  std::cout << *p << " " << q.use_count() << " " << w.use_count() << " " << w.expired() << "\n";
  p.reset();
  q.reset();
  std::cout << w.expired() << "\n";
  return w.expired() ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(7);
  std::weak_ptr<int> w(p);
  std::shared_ptr<int> s = w.lock();
  bool ok = s && *s == 7 && !w.expired();
  w.reset();
  std::cout << ok << " " << w.expired() << "\n";
  return (ok && w.expired()) ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
struct S : std::enable_shared_from_this<S> { int v = 3; };
int main() {
  auto p = std::make_shared<S>();
  auto q = p->shared_from_this();
  std::cout << q->v << " " << p.use_count() << "\n";
  return (q.use_count() == 2 && q->v == 3) ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  auto p = std::make_shared<int>(1);
  std::weak_ptr<int> w(p);
  p.reset();
  try { auto s = w.lock(); std::cout << (s ? "got" : "null") << "\n"; return 0; }
  catch (const std::bad_weak_ptr&) { std::cout << "bad\n"; return 1; }
}
''')
C.append(r'''#include <memory>
#include <iostream>
struct D { void operator()(int* p) const { delete p; } };
int main() {
  std::unique_ptr<int, D> p(new int(5));
  std::default_delete<int> d;
  int* raw = new int(9);
  d(raw);
  std::cout << *p << "\n";
  return *p == 5 ? 0 : 1;
}
''')
C.append(r'''#include <new>
#include <iostream>
int main() {
  std::new_handler old = std::set_new_handler(nullptr);
  std::new_handler cur = std::get_new_handler();
  std::cout << (cur == nullptr) << "\n";
  std::set_new_handler(old);
  return cur == nullptr ? 0 : 1;
}
''')
C.append(r'''#include <new>
#include <iostream>
int main() {
  std::bad_array_new_length e;
  std::bad_alloc* b = &e;
  std::cout << (b != nullptr) << " " << e.what() << "\n";
  return 0;
}
''')
C.append(r'''#include <memory>
#include <iostream>
struct S { int v = 4; int f() const { return v; } };
int main() {
  S s;
  S* p = std::addressof(s);
  int S::* m = &S::f;
  std::cout << (p->*m)() << " " << (p == &s) << "\n";
  return ((p->*m)() == 4 && p == &s) ? 0 : 1;
}
''')

emit(B, C)
