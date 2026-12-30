// N3911 — std::void_t. Detection idiom: member type, expression, partial-specialization dispatch.
#include <type_traits>
#include <cstdio>
#include <vector>
#include <string>
#include <utility>

template <typename, typename = void> struct has_type_member : std::false_type {};
template <typename T> struct has_type_member<T, std::void_t<typename T::type>> : std::true_type {};

template <typename, typename = void> struct has_pre_inc : std::false_type {};
template <typename T> struct has_pre_inc<T, std::void_t<decltype(++std::declval<T&>())>> : std::true_type {};

template <typename, typename = void> struct has_subscript : std::false_type {};
template <typename T> struct has_subscript<T, std::void_t<decltype(std::declval<T&>()[std::declval<int>()])>> : std::true_type {};

template <typename T, typename = void> struct engine { static const char* kind() { return "generic"; } };
template <typename T> struct engine<T, std::void_t<typename T::value_type>> { static const char* kind() { return "container"; } };

struct WithType { using type = int; };
struct NoType {};
struct WithInc { WithInc& operator++() { return *this; } };

int main() {
  static_assert(std::is_same<std::void_t<>, void>::value, "void_t<> is void");
  static_assert(std::is_same<std::void_t<int, double, int>, void>::value, "void_t collapses");
  static_assert(std::is_same<std::void_t<std::void_t<int>>, void>::value, "nested void_t");
  static_assert(has_type_member<WithType>::value, "WithType has ::type");
  static_assert(!has_type_member<NoType>::value, "NoType has no ::type");
  static_assert(!has_type_member<int>::value, "int has no ::type");
  static_assert(has_pre_inc<WithInc>::value, "WithInc has ++");
  static_assert(has_pre_inc<int>::value, "int has ++");
  static_assert(!has_pre_inc<NoType>::value, "NoType has no ++");
  static_assert(has_subscript<std::vector<int>>::value, "vector has []");
  static_assert(!has_subscript<int>::value, "int has no []");
  std::printf("void_t ok has_type=%d/%d/%d has_inc=%d/%d/%d has_sub=%d/%d engine=%s/%s/%s\n",
              (int)has_type_member<WithType>::value, (int)has_type_member<NoType>::value, (int)has_type_member<int>::value,
              (int)has_pre_inc<WithInc>::value, (int)has_pre_inc<int>::value, (int)has_pre_inc<NoType>::value,
              (int)has_subscript<std::vector<int>>::value, (int)has_subscript<int>::value,
              engine<int>::kind(), engine<std::vector<int>>::kind(), engine<std::string>::kind());
  return 0;
}
