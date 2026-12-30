// N1836/N2240/N2244/N2255/N2342/N2984/N3142 Type traits (C++11): the <type_traits> toolkit —
// integral_constant/is_same/is_integral/is_convertible/is_base_of/is_constructible/
// enable_if/conditional/decay/remove_reference/add_pointer/make_signed/rank/extent,
// and the C++11 addition is_trivially_copyable / is_standard_layout / underlying_type.
#include <cstdio>
#include <type_traits>
struct Base { int b; };
struct Derived : Base { double d; };
struct Empty {};
struct Virt { virtual ~Virt() {} };
enum class Color : unsigned char { Red, Green };
template<class T> typename std::enable_if<std::is_integral<T>::value, int>::type
pick(T) { return 1; }
template<class T> typename std::enable_if<!std::is_integral<T>::value, int>::type
pick(T) { return 2; }
int main() {
    static_assert(std::is_same<std::remove_reference<int&&>::type, int>::value, "remove_reference");
    static_assert(std::is_same<std::decay<const int&>::type, int>::value, "decay");
    static_assert(std::is_same<std::add_pointer<int>::type, int*>::value, "add_pointer");
    static_assert(std::is_same<std::make_signed<unsigned>::type, int>::value, "make_signed");
    static_assert(std::is_same<std::underlying_type<Color>::type, unsigned char>::value, "underlying_type");
    static_assert(std::is_integral<int>::value && !std::is_integral<double>::value, "is_integral");
    static_assert(std::is_same<std::conditional<true, int, double>::type, int>::value, "conditional");
    static_assert(std::is_same<std::conditional<false, int, double>::type, double>::value, "conditional2");
    static_assert(std::is_convertible<Derived*, Base*>::value, "is_convertible");
    static_assert(std::is_base_of<Base, Derived>::value && !std::is_base_of<Derived, Base>::value, "is_base_of");
    static_assert(std::is_constructible<Base>::value && !std::is_constructible<Base, int, int>::value, "is_constructible");
    static_assert(std::is_trivially_copyable<int>::value && !std::is_trivially_copyable<Virt>::value, "is_trivially_copyable");
    static_assert(std::is_standard_layout<Base>::value && !std::is_standard_layout<Virt>::value, "is_standard_layout");
    static_assert(std::is_empty<Empty>::value && !std::is_empty<Base>::value, "is_empty");
    static_assert(std::is_polymorphic<Virt>::value && !std::is_polymorphic<Base>::value, "is_polymorphic");
    static_assert(std::rank<int[2][3]>::value == 2 && std::extent<int[2][3], 0>::value == 2, "rank/extent");
    static_assert(std::integral_constant<int, 5>::value == 5, "integral_constant");
    std::printf("%d %d %d\n", pick(1), pick(1.0), (int)std::is_same<int, int>::value);
    return 0;
}
