// 02-derived_from — std::derived_from<Derived,Base> (ISO [concept.derived])
// 穿透用例：约束模板 + 私有继承反例 + 二义基类 + cv 限定。
#include <concepts>
#include <iostream>
#include <type_traits>

class A {};
class B : public A {};
class C : private A {};
class D : protected A {};
class V1 : virtual A {};
class V2 : virtual A {};
class Amb : public V1, public V2 {};                 // A 二义
struct E : B {};
class CPub : public C {};                             // 私有继承链仍不可转换

template <std::derived_from<A> T> int base_of(T&) { return 1; }
template <class T> requires std::derived_from<T, A> int is_derived(T) { return 2; }

int main() {
  B b; E e;
  std::cout << "use=" << base_of(b) << ',' << base_of(e) << is_derived(B{}) << is_derived(e)
            << "|d=" << std::derived_from<B, B> << std::derived_from<int, int>
            << std::derived_from<B, A> << std::derived_from<C, A> << std::derived_from<D, A>
            << std::derived_from<Amb, A> << std::derived_from<V1, A> << std::derived_from<CPub, A>
            << std::derived_from<A, B> << std::derived_from<B, int>
            << std::derived_from<const B, A> << std::derived_from<volatile B, A>
            << std::derived_from<const volatile B, const A>
            << std::derived_from<B&, A> << std::derived_from<B*, A>
            << "|base=" << std::is_base_of_v<A, C> << std::is_base_of_v<A, D> << std::is_base_of_v<A, Amb>
            << "|conv=" << std::is_convertible_v<const volatile C*, const volatile A*>
            << "|st=" << (std::derived_from<B, A> == (std::is_base_of_v<A, B> && std::is_convertible_v<const volatile B*, const volatile A*>))
            << (std::derived_from<C, A> == (std::is_base_of_v<A, C> && std::is_convertible_v<const volatile C*, const volatile A*>))
            << '\n';
  return 0;
}
