// P0013R1 — Logical operator type traits: conjunction, disjunction, negation (short-circuiting).
#include <cstdio>
#include <type_traits>

// A trait that is ill-formed when instantiated with an int that is not DefaultConstructible-like
template <class T> struct has_value : T { };
template <class T> struct ill_formed_for_void { using type = typename T::nope; };

struct A {};
struct B : A {};
template <class T> struct is_base_of_a : std::is_base_of<A, T> {};

int main() {
  static_assert(std::conjunction<>::value, "empty conjunction is true");
  static_assert(!std::disjunction<>::value, "empty disjunction is false");
  static_assert(std::negation<std::false_type>::value, "");
  static_assert(!std::negation<std::true_type>::value, "");
  static_assert(std::conjunction<std::true_type, std::true_type>::value, "");
  static_assert(!std::conjunction<std::true_type, std::false_type>::value, "");
  static_assert(std::disjunction<std::false_type, std::true_type>::value, "");
  static_assert(!std::disjunction<std::false_type, std::false_type>::value, "");

  // short-circuit: the second argument is NOT instantiated when the first decides the answer
  using sc1 = std::conjunction<std::false_type, ill_formed_for_void<int>>;
  using sc2 = std::disjunction<std::true_type, ill_formed_for_void<int>>;
  static_assert(sc1::value == false, "conjunction short-circuits");
  static_assert(sc2::value == true, "disjunction short-circuits");

  static_assert(std::conjunction<is_base_of_a<B>, std::is_default_constructible<B>>::value, "B is A and trivial");
  static_assert(!std::conjunction<is_base_of_a<int>, std::is_default_constructible<int>>::value, "");
  static_assert(std::disjunction<is_base_of_a<int>, is_base_of_a<B>>::value, "B is an A");

  // negation::type is the negated trait
  static_assert(std::is_same<std::negation<std::is_integral<int>>::type, std::false_type>::value, "");

  // These are distinct types (a conjunction of one trait has an integral_constant base)
  static_assert(std::is_base_of<std::integral_constant<bool, false>, sc1>::value, "");
  static_assert(std::is_base_of<std::integral_constant<bool, true>, sc2>::value, "");

  std::printf("conj=%d disj=%d neg=%d sc=%d/%d n1=%d/%d\n",
              (int)std::conjunction<std::true_type, std::true_type>::value,
              (int)std::disjunction<std::false_type, std::true_type>::value,
              (int)std::negation<std::false_type>::value,
              (int)sc1::value, (int)sc2::value,
              (int)std::conjunction<std::true_type>::value, (int)std::disjunction<std::false_type>::value);
  return 0;
}
