#include <memory>
#include <type_traits>
template<class P, class = void> struct nd : std::false_type {};
template<class P> struct nd<P, std::void_t<decltype(*std::declval<P>())>>
 : std::bool_constant<noexcept(*std::declval<P>())> {};
static_assert(!nd<std::unique_ptr<void>>::value);
int main(){}
